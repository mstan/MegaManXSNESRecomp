# Contributing

Thank you for helping improve Mega Man X SNES Recomp. The project keeps ROM
data and generated game code out of Git, so a working checkout has two explicit
inputs: the pinned `snesrecomp` submodule and your own legally obtained ROM.

## Build from source

Clone recursively, then build through the engine using the original ROM:

```sh
git clone --recurse-submodules https://github.com/mstan/MegaManXSNESRecomp.git
cd MegaManXSNESRecomp
python snesrecomp/tools/build_game.py --title . --rom /path/to/mmx.sfc --build-dir build --cache ../snes-cache
```

The engine supplies the quick HLE profile, MinGW Windows toolchain selection,
generation, launcher and shared caches. Generated C and declarations stay in
the build tree. Keep ROMs and generated code out of Git. Packaging uses
`snesrecomp/tools/package_game.py`; see the engine's `docs/TITLE_BUILD.md`.

### Build with X1 Zero

Build the native `mmx_project_zero_pack` target. Pass the USA Rev 1 Mega Man X
ROM, the Project Zero v1.0 IPS, the USA Mega Man X3 ROM for the shared health
badge, and an output path to the tool, in that order.

```bash
cmake --build build-dev --target mmx_project_zero_pack
build-dev/mmx_project_zero_pack /path/to/mmx.sfc /path/to/project-zero.ips /path/to/mmx3.sfc /path/to/project-zero-assets.bin
cmake -S . -B build-dev -DMMX_PROJECT_ZERO_ASSET_PACK=/path/to/project-zero-assets.bin
cmake --build build-dev --target MegaManXSNESRecomp
```

The USA executable embeds the verified character pack. Keep the source files
and generated pack outside Git. A build without the pack offers the X3-based
Zero styles. Cross-builds can use a pack made with the native tool.

The shared build command regenerates when the recompiler, recipe or hook inputs change.

For the ROM-backed X3 Zero saber benchmark, build `mmx_state_tests` with
`-DMMX_STATE_TESTS=ON` and run it with the X1 ROM from an empty working
directory. Set `MMX_ZERO_SABER_PERF_TEST=1`, `MMX_REPLAY_RECORD=0`,
`SDL_AUDIODRIVER=dummy` and `MMX_ZERO_TEST_ASSETS` to the locally extracted
X3 Zero cache. Add `MMX_BOSS_RUSH_TEST=1` and set `MMX_BOSS_RUSH_ZERO` to
the same cache to measure Boss Rush. The test writes `saber-performance.csv`,
warms each scenario before comparing diagnostics off/on, separates simulation
and drawing costs, and requires byte-identical resulting snapshots. Cases
cover idle, repeated swings, positioned real boss hits, and the full native
charge/two-buster/saber input chain. Readiness is bypassed only for the isolated
swing probes; the full-chain probe instead protects the player while charging.
For the same comparison in local co-op, add `MMX_PERF_COOP=1` for campaign, or
set `MMX_BOSS_RUSH_COOP` to the Zero cache and `MMX_BOSS_RUSH_COOP_P1_ZERO=1`
for Boss Rush. Port 1 attacks as Zero; port 2 remains X.

For native block-crushing checks, run `mmx_state_tests` from an empty working
directory with the X1 ROM, `MMX_ZERO_BLOCKS_TEST=1`, `MMX_ZERO_TEST_ASSETS`
pointing to the extracted X3 Zero cache, `MMX_REPLAY_RECORD=0`, and
`SDL_AUDIODRIVER=dummy`. The test arranges contact with a real Flame Mammoth
block and calls the native head/foot destruction routines through compiled
and interpreted execution; it checks Zero's innate abilities, X's upgrade
gates, and unchanged inventory in both behavior
modes. It does not validate the full route to the capsule.

## Change the framework dependency

The `snesrecomp` gitlink is the single source of truth for the framework
revision. Normal game-only changes should leave it untouched.

For coordinated framework work, create a branch inside the submodule, commit
and push that change first, then stage the new gitlink in this repository:

```bash
git -C snesrecomp switch -c your-branch
# edit, test, commit, and push snesrecomp
git add snesrecomp
git diff --cached --submodule=log -- snesrecomp
```

Use the committed engine pin. Coordinate engine changes through an engine
pull request, then move the title pin to the merged default-branch commit.
Release packaging requires clean, committed source and initialized dependencies.

## Before opening a pull request

- Initialize dependencies with `git submodule update --init --recursive`; confirm `git submodule status --recursive`
  has no `-`, `+`, or `U` prefix.
- Build the targets affected by the change and run CTest with
  `--output-on-failure`.
- Run `git diff --check` and inspect `git status --short` for ROMs, generated
  sources, build trees, or unrelated files.
- Describe which platforms and real runtime paths were exercised. Keep human
  gameplay validation separate from automated coverage.

## Licensing

License each contribution under the terms already applicable to the files
being changed. For contributions to code covered by the
[PolyForm Noncommercial License](LICENSE), also grant the
[additional permissions in `PERMISSIONS.md`](PERMISSIONS.md) for the rights
you control in your contribution, and authorize Matthew Stanley to grant
those same additional permissions for it.

These terms do not replace the licenses of third-party code or project
components expressly licensed under other terms. Do not contribute material
you lack permission to license, or copy from incompatible or proprietary sources.
