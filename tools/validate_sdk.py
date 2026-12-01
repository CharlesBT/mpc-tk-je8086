#!/usr/bin/env python3
"""Run the MPC Plugin SDK 1.1 validator for JE-8086's ARM64-only package."""

import argparse
import importlib.util
import json
from pathlib import Path


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("sdk", type=Path)
    parser.add_argument("folder", type=Path)
    parser.add_argument("--params", type=Path, help="parameter metadata dumped by SDK host_sim")
    parser.add_argument("--strict", action="store_true", help="treat SDK warnings as errors")
    args = parser.parse_args()

    if (args.sdk / "VERSION").read_text(encoding="utf-8").strip() != "1.1":
        parser.error("MPC Plugin SDK 1.1 required")

    manifest = json.loads((args.folder / "plugin.json").read_text(encoding="utf-8"))
    if manifest.get("format") != "vst2" or "file32" in manifest:
        parser.error("JE-8086 requires format=vst2 and ships only file64")

    spec = importlib.util.spec_from_file_location("sdk_validate", args.sdk / "tools" / "validate.py")
    validator = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(validator)
    # SDK 1.1 defaults to a two-architecture package. Keep its ELF and skin checks intact.
    validator.REQUIRED_PLUGIN_KEYS = tuple(key for key in validator.REQUIRED_PLUGIN_KEYS if key != "file32")

    print("MPC Plugin SDK 1.1 validation (ARM64)")
    return validator.validate(str(args.folder), str(args.params) if args.params else None, args.strict)


if __name__ == "__main__":
    raise SystemExit(main())
