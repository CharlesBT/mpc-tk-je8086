# Gearmulator 2.2.28 on MPC One Gen 2

The candidate uses Gearmulator's updated JP-8000 board, H8/3002 core and native ESP JIT. The MPC adapter owns the live and offline audio queues, SDK identity, parameter slots and project state. The reference is the local MPC optimization snapshot at `abf0f58`. The tested candidate source is `fe09487`.

Both binaries were built with Zig Release for `aarch64-linux-gnu.2.36`, targeting Cortex-A55, and MPC Plugin SDK 1.1 at `c2a720c87dd68cec2d95fe0382099f9b279c3707`. Tests ran in an isolated VST host on an MPC One Gen 2 with 4 GB of RAM and kernel `6.18.44-imb-2026-08-10-rt6`. Both runs used copies of the same JP-8000 1.05 ROM and SRAM, the Chariots U preset, and 128-frame blocks. The sustained playback and memory runs used 44.1 kHz with the skin closed.

| Binary | SHA-256 |
| --- | --- |
| Reference | `15423bbceeea7fc8ea2b5446524043ea10fb6982df2e30f521f25be28b645bed` |
| Gearmulator 2.2.28 candidate | `c3781b8ba92afb92705bedf26d6d17a3227955292b9dfc05b32096630fe46ad2` |

| Measured condition | Reference | Candidate |
| --- | ---: | ---: |
| PSS with one live instance | 11.0 MiB | 16.8 MiB |
| PSS with four live instances | 39.4 MiB | 61.6 MiB |
| Average process CPU with four instances holding notes, percentage of one core | 191.0% | 155.9% |
| Latest onset with four instances, including the patch attack and audio queue | 1,932 frames | 1,811 frames |
| Audio dropouts across four instances in a 60-second run | 0 | 0 |

CPU and onset values come from two passes per binary. Each candidate pass restarted four instances after a pause and generated audio on all four without a dropout. The audio producer used zero CPU ticks during the paused windows. Separating the ESP compiler threads from the producer's CPU mask corrected the dropouts observed in earlier migration variants. The candidate still has a higher resident memory cost than the reference.

- The H8 and ESP memory tests passed on ARM64. The BoardThread tests passed on ARM64 with direct rendering and with nonzero lookahead. Native tests covered H8 CPU and peripheral behavior, the ESP JIT worker and native/interpreter parity.
- The candidate read a 7,700-byte state saved by the reference and restored the edited cutoff to the same value. ROM absence produced the expected error.
- The lifecycle run passed removal during playback, state restore and close during boot. After the last close the host returned to one thread, three descriptors, and zero plugin mappings. It retained 18.3 MiB of PSS at 60 seconds. A separate allocator run showed about 18.5 MiB free in glibc arenas after the four instances closed.
- The explicit offline render at 44.1 kHz and the accelerated callback sequence at 48 kHz produced uninterrupted audio in the harness, followed by live playback. Arrange bounce on a distinct track and playback after reopening the project with the instrument muted remain to be verified in the MPC application.
- SDK 1.1 strict package validation passed with zero errors and warnings. The two device-side SDK dumps had identical metadata for all 306 parameter slots.

Local test evidence is in `build/gearmulator-2.2.28/mpc-one-g2-full.log` for the reference and interim candidate, `mpc-one-g2-affinity.log` for the final candidate and `package-validation-strict.log` for the packaged binary.

## Optimisation CPU et RAM du 2 décembre 2026

La référence de cette passe est le binaire Gearmulator 2.2.28 issu de `fe09487`, SHA-256 `c3781b8ba92afb92705bedf26d6d17a3227955292b9dfc05b32096630fe46ad2`. Le candidat résout les routes GRAM des JP-8000 et JP-8080 à la compilation. Le bus H8 réserve les tables d’indices par ligne aux zones de 4 Kio où les mappages diffèrent. L’adaptateur transfère le tampon de ROM au constructeur de l’appareil après l’extraction des presets, ce qui retire une copie de 512 Kio par instance JP-8000 en fonctionnement.

Le candidat ARM64 Release cible Cortex-A55 avec Zig, glibc 2.36 et le SDK 1.1. Son SHA-256 est `e9a7801c9e72ebc07727d964a55e13528bbe2c9a9b760d6c0689a473acb64420`. Le paquet ne diffère de la référence que par le binaire. La validation SDK stricte a donné zéro erreur et zéro avertissement avec le relevé de paramètres de la référence. Le relevé du candidat reste à faire.

| Vérification locale | Référence | Candidat |
| --- | ---: | ---: |
| Mémoire privée engagée par bus H8 sur Windows x64, médiane de trois essais de 16 bus | 17 070,8 Kio | 16 617,2 Kio |
| Séquence synthétique ASIC JP-8000 sur Windows x64, médiane de quatre passes | 1 020,2 ms | 993,4 ms |
| Séquence synthétique ASIC JP-8080 sur Windows x64, médiane de quatre passes | 1 269,9 ms | 1 149,9 ms |

Les séquences ASIC utilisent des transferts GRAM synthétiques et 3,53 millions de trames sans ROM. Leurs empreintes sont identiques entre référence et candidat pour chaque carte. La dispersion des mesures JP-8000 dépasse l’écart des médianes. La mémoire privée du test H8 diminue de 453,6 Kio par bus. Le gain de PSS du plugin et le gain de CPU en lecture restent à mesurer sur la One Gen 2.

Les six tests Windows x64 ciblés passent, dont les superpositions de périphériques à cheval sur deux pages. Le test exhaustif de parité ESP x64 a dépassé 35 s sur les deux versions, après cinq sous-tests sans échec. La validation audio avec ROM et l’exécution des tests ARM64 restent à faire. Journaux, paquet et préparation du test A/B dans `build/gearmulator-optimization/`. La commande locale `python build/gearmulator-optimization/run-mpc-ab.py full --prepare-only` a contrôlé la préparation des neuf fichiers du banc d’essai.

Le relevé `native-core-ctest.log` identifie les six tests réussis en 3,67 s. Il couvre `je8086_h8_memory`, `je8086_esp_memory`, `h8300h_cpu`, `h8300h_periph`, `h8300h_periph2320` et `jitCompileWorkerTest`. La branche de travail part de `194f20c`. Le binaire candidat est identifié ci-dessus par son empreinte.

### Essais MPC à lancer après accord

Utiliser d’abord l’hôte VST isolé, puis l’application MPC One Gen 2 avec une copie du projet. Comparer les deux binaires ARM64 Release avec la même ROM 1.05, le même SRAM, le preset Chariots U et des blocs de 128 trames à 44,1 kHz. Relever les SHA-256 des binaires et du skin, le modèle, le firmware, le stockage et les CPU autorisés. Faire les passes CPU dans l’ordre référence, candidat, candidat, référence. Vérifier de nouveau à 48 kHz quand le cas l’exige.

| Cas | Essai en attente | Critère |
| --- | --- | --- |
| BLD-01, BLD-02, UI-01 | Exécuter les tests bas niveau ARM64, extraire l’identité VST et les 306 paramètres depuis les deux binaires, puis valider le paquet avec le relevé du candidat. | ABI ARM64, identité, ordre, types, valeurs initiales et plages identiques. Validation SDK stricte et 13 pages Q-Link valides. |
| PERF-01 | Mesurer avec 1, 2 et 4 instances pendant la pause des callbacks, les callbacks silencieux, un accord tenu et les changements répétés de presets. Relever par processus et par thread le CPU, la durée de boot, le p99 et le maximum des callbacks, les dépassements de délai, les dropouts et les délais de reprise et d’apparition du signal après Note On. | Présenter le CPU en pourcentage d’un cœur. Comparer les callbacks à la période de 2,90 ms, confirmer la reprise et vérifier l’absence de hausse reproductible de la charge, des délais et des dropouts. |
| PERF-02, LIF-02 | Faire au moins deux passes de 60 s à quatre instances, puis une session longue dans l’application. Relever le pic de chargement, la PSS stabilisée à 1, 2 et 4 instances, puis la mémoire résiduelle immédiatement et à 60 s après retrait. Comparer skin fermé et ouvert, `MemAvailable`, PSS anonyme, pages verrouillées, hugetlb et cache graphique. | Diminution du pic ou de la PSS marginale reproductible. Zéro dropout sur les passes à quatre instances, sortie et délai de démarrage comparables. Pas de croissance résiduelle inexpliquée sur des cycles répétés. Profiler les allocations séparément si nécessaire. |
| LIF-01, CNT-01 | Retirer une instance pendant le boot, la restauration ou la lecture et vérifier l’instance qui continue. Après le dernier retrait, relever les threads, descripteurs et mappings. Charger sans ROM sur une copie de test, puis réessayer avec une ROM valide. | L’instance restante joue. Retour des ressources du plugin aux valeurs de départ. Le message d’erreur ROM s’affiche et le chargement suivant fonctionne. |
| AUD-01, AUD-03, AUD-04 | Jouer notes, accords, relâchement, panic et transport. Tester des blocs de tailles différentes et le passage 44,1/48 kHz. Tester le rendu explicite à 44,1 kHz et accéléré à 48 kHz dans l’hôte isolé, deux prises, puis interruption et retour en lecture directe. | Audio fini et stéréo, événements et relâchement corrects, absence de trous et reprise correcte. |
| AUD-05 | Dans l’Arrangeur, faire deux bounces vers une piste audio distincte et tester le workflow de rééchantillonnage s’il est disponible. Préparer des notes à des positions connues, une automation audible et une queue de son. Couper la source, lire le clip, sauvegarder, fermer et rouvrir le projet, puis rejouer le clip. | Position et durée correctes, automation, queue et stéréo audibles, lecture autonome après réouverture et retour au jeu direct. |
| STA-01 à STA-04, CNT-02, CNT-03 | Restaurer un état de référence, un projet ancien représentatif et des états édités sur deux instances, y compris avant le premier rendu et après une pause. Tester restauration invalide, sélection rapide des presets et réouverture du projet. | Les sons, éditions, assignations et automations de chaque piste survivent à la réouverture. L’état invalide laisse l’état courant utilisable. |
| UI-02, PAR-01, PAR-02 | Vérifier les pages et menus du skin, les gestes tactiles, les paramètres et l’automation du preset. Tourner l’encodeur Q-Link physique sur le filtre et comparer avec les valeurs voisines. Fermer puis rouvrir le skin pendant la lecture. | L’encodeur modifie uniquement le paramètre surligné, avec le changement sonore attendu. Le son continue quand le skin se ferme. |
| REL-01, REL-02 | Charger le paquet sur un environnement de test, vérifier la mise à niveau avec une copie d’un projet existant, puis consigner les résultats et le binaire réellement chargé. | Le projet et les contenus utilisateur restent utilisables. Les résultats identifient le modèle, le firmware et le SHA-256 exact de chaque binaire. |
