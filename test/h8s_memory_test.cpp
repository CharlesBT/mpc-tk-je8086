#include "h8s.hpp"

#include <cstdio>
#include <memory>

namespace {
class Device : public H8SDevice {
public:
	explicit Device(uint8_t tag) : tag(tag) {}

	uint8_t read(uint32_t address) override { return tag ^ (address & 0xff); }
	void write(uint32_t address, uint8_t value) override {
		lastAddress = address;
		lastValue = value;
	}

	uint8_t tag;
	uint32_t lastAddress = 0;
	uint8_t lastValue = 0;
};
}

int main() {
	auto cpu = std::make_unique<h8state>();
	Device gap(0x10), registers(0x20), timer(0x30);

	cpu->memmap(&gap, 0x101, 0x200);
	cpu->memmap(&registers, 0x1ff, 2);
	cpu->memmap(&timer, 0x100, 1);
	cpu->memmap(&gap, 0x300, 0x100); // Replace an entire mixed page.
	cpu->memmap(&registers, 0x310, 2); // Split a uniform page again.
	cpu->memmap(&timer, 0xffffff);
	cpu->memmap(&gap, 0x500, 0x200);
	cpu->memmap(&registers, 0x510);
	if (cpu->read8(0x510) != registers.read(0x510) ||
		cpu->read8(0x610) != gap.read(0x610)) {
		std::fputs("A partial override changed another page sharing the same device\n", stderr);
		return 1;
	}

	for (int address = 0; address < 0x500; ++address) {
		uint8_t expected = 0;
		if (address == 0x100) expected = timer.read(address);
		else if (address == 0x1ff || address == 0x200 || address == 0x310 || address == 0x311)
			expected = registers.read(address);
		else if (address > 0x100 && address < 0x400) expected = gap.read(address);
		if (static_cast<uint8_t>(cpu->read8(address)) != expected) {
			std::fprintf(stderr, "Unexpected device at %#x\n", address);
			return 1;
		}
	}

	// Plain bytes on mixed pages and on the next page must still be writable.
	cpu->write16(0x4243, 0xff);
	cpu->write32(0x51525354, 0xfffffe);
	cpu->write16(0x6162, 0x3ff);
	if (cpu->memory[0xff] != 0x42 || cpu->memory[0xfffffe] != 0x51 ||
		cpu->memory[0] != 0x53 || cpu->memory[1] != 0x54 || cpu->memory[0x400] != 0x62 ||
		timer.lastAddress != 0xffffff || timer.lastValue != 0x52 ||
		gap.lastAddress != 0x3ff || gap.lastValue != 0x61 ||
		cpu->read32(0xfffffe) != 0x51cf5354 || cpu->read16(0xff) != 0x4230) {
		std::fputs("Unexpected cross-page or wrapped memory access\n", stderr);
		return 1;
	}

	auto other = std::make_unique<h8state>();
	if (other->memory[0xfffffe] != 0 || other->memory[0] != 0 || other->read8(0x510) != 0) {
		std::fputs("H8S address space is not zeroed and private\n", stderr);
		return 1;
	}

	std::printf("H8S memory mapping OK (%zu bytes of inline state)\n", sizeof(h8state));
}
