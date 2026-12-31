# mm3d-decomp

[![Code](https://nojcc.github.io/mm3d-decomp/badges/code.svg)](https://nojcc.github.io/mm3d-decomp/)
[![Functions](https://nojcc.github.io/mm3d-decomp/badges/functions.svg)](https://nojcc.github.io/mm3d-decomp/functions)
[![CI](https://github.com/nojcc/mm3d-decomp/actions/workflows/pr.yml/badge.svg)](https://github.com/nojcc/mm3d-decomp/actions/workflows/pr.yml)

**Project site: https://nojcc.github.io/mm3d-decomp/**

Reverse engineering (RE) and decompilation of *The Legend of Zelda: Majora's Mask 3D*
(Nintendo 3DS, 2015, Grezzo / Nintendo). The goal is to recover the game's
structures, functions and behavior from the retail executable, one source file
at a time, with every name and layout backed by evidence from the binary or
from the running game.

| key | product code | title ID | region | version | `code.bin` md5 | status |
|-----|--------------|----------|--------|---------|----------------|--------|
| `us` | CTR-P-AJRE | 0004000000125500 | USA | 1.1 (Rev 1) | `44ff75629b2902c5135b9040e115e979` | primary target |
| `us_1.0` | CTR-P-AJRE | 0004000000125500 | USA | 1.0 | `642437817cee4a6ee73c4518fd1fe71f` | address map only |

MM3D has no public decompilation and ships with no symbols. Everything in this
repository comes from the retail code image and from watching the game run.

## Goal

Recover MM3D's code as readable C/C++ and document its data, organized by the
original source files the developers' own assert strings name (`z_player.cpp`,
`z_play.cpp`, `MenuMapState.cpp`, and about 100 more). The project only studies
the game. **There is no port and no game data in this repository.**

### Scope

| Piece | On the cartridge | In scope | State today |
|---|---|---|---|
| Main executable | ExeFS `.code`, about 5.9 MB loaded at `0x00100000` | yes | every function's address and size in [`config/us/functions.csv`](./config/us/functions.csv), names in `symbols/functions.csv`, progress on the [site](https://nojcc.github.io/mm3d-decomp/) |
| Structures and globals | inside `.code` | yes | `include/z3D*.h` |
| Asset formats | RomFS (`.gar`, `.gar.lzs`, `.zsi`, `.cmb`, `.csab`, `.gzf`) | yes, as formats | `docs/formats/` |
| System modules and SDK | firmware, `nn::` libraries | no | not studied |

### Build

Unpatched USA **1.1** (Rev 1, remaster version 2), the last version Nintendo
released. `code.bin` is the decompressed ExeFS `.code`, `0x5B1000` bytes loaded
at `0x00100000`; [`config/versions.json`](./config/versions.json) has its hashes
and segment layout.

It was compiled with ARM Compiler (armcc) **5.04 build 82** and OoT3D's flags, `-O3 -Otime`.
This is **confirmed**: every matched C function compiles to the game's bytes with these flags and
to different bytes with the others ([`docs/compiler.md`](./docs/compiler.md)). Nintendo's SDK,
linked in among the game's code, was built with an older compiler ([`docs/sdk.md`](./docs/sdk.md)).

Earlier work on this project used USA 1.0's layout (the one Project
Restoration's patches rebuild 1.1 into). Every address in the repository has
been converted to 1.1 with `tools/version_map.py`, which pairs the two
versions' functions and data. To convert an address from older notes or from a
Project Restoration build:

```bash
python3 tools/version_map.py 0x1F6524      # -> 001f6314
```

[`docs/versions.md`](./docs/versions.md) lists what 1.1 changed.

## How it works

- **Matching C.** `src/game/*.cpp` holds C that armcc 5.04, with Grezzo's settings, compiles to
  the exact bytes of the original functions. `compile.py` splices each one into your own
  `code.bin` at its address and checks the md5 of the result
  ([`docs/build_pipeline.md`](./docs/build_pipeline.md)). Most of it so far is zeldaret's C for
  OoT3D and the N64 game, which share the engine ([`docs/oot3d_shared.md`](./docs/oot3d_shared.md)).
- **Static RE.** `tools/extract_code.py` pulls the executable out of a decrypted dump. Ghidra (headless) analyzes it, and the scripts in `tools/` list functions and
  decompile them by address. `tools/source_locations.py` maps functions to source files from the game's assert
  strings ([`docs/source_file_attribution.md`](./docs/source_file_attribution.md)).
- **Live RE.** Names and field layouts are checked against the running game in an emulator. A
  name stays out of the repository until the evidence supports it.

Related work this project draws on (licenses and how each is used are in
[`docs/prior-art.md`](./docs/prior-art.md)):
- [zeldaret/mm](https://github.com/zeldaret/mm), the N64 decompilation of the
  engine's ancestor
- [Project Restoration](https://github.com/leoetlino/project-restoration), for
  struct names

## Layout

```
.
├── src/game/                 the matched C, one .cpp per original source file
├── include/                  z3D*.h (structures, by subsystem), functions.h, variables.h, types.h
├── symbols/                  names: functions.csv and data.csv (vaddr,name)
├── config/                   versions, the md5, us/functions.csv (every function's address and size)
├── progress/report.json      the progress report (objdiff)
├── docs/                     findings per subsystem, file formats, build docs
├── tools/                    build helpers, checks, Ghidra scripts, the site's data
├── site/                     the project site (React, TypeScript, Tailwind)
├── tests/                    the test suite CI runs
├── compile.py                the build: compile, splice, link, check
├── orig/                     your code.bin and exheader (gitignored)
├── tools_cache/              the compiler (gitignored)
└── build/                    build output (gitignored)
```

## Setup

You need your own legally dumped and decrypted copy of the game (a GodMode9
"decrypted" `.3ds`, or a decrypted `.cia`). This repository ships no game data.
Never commit any.

```bash
# 1. Extract and decompress the executable. Checks the hashes against
#    config/versions.json and says which version it is.
python3 tools/extract_code.py "<your USA 1.1 dump>.3ds" scratch/v11

# 2. Analyse it with Ghidra 12 (headless) and export the function list to
#    build/decomp/v11_functions.csv.
tools/ghidra/analyze.sh v11
```

To use the address map, do the same for a USA 1.0 dump into `scratch/v10`
(`analyze.sh v10`), then run `python3 tools/version_map.py`.

The Python scripts under `tools/` (`DumpDecomp.py` and the attribution scripts)
are Jython. Ghidra 12 no longer ships Jython, so run them with PyGhidra or an
older Ghidra:

```bash
MM3D_DECOMP_OUT=$PWD/build/decomp DECOMP_TARGETS=0x001f5c78 \
  analyzeHeadless build/ghidra-v11 mm3d_v11 -process code.bin -noanalysis \
    -scriptPath tools -postScript DumpDecomp.py
```

Builds run in Docker, so every platform uses the same Linux toolchain.
`docker/Dockerfile` defines the image; `tools/docker-build.sh` runs a command in it
with the repository at `/src` (the compiler is in `tools_cache/`, inside the
checkout). `compile.py` calls it for you when wibo is not on the path.

## Measuring progress

Progress is the share of the game's code that is decompiled into C that compiles to
the original bytes. It is measured by [objdiff](https://github.com/encounter/objdiff)
and committed as [`progress/report.json`](./progress/report.json):

```bash
tools/progress.sh
```

- **What counts:** every function in `.text`, by its code size (without the literal
  pool at its end), from [`config/us/functions.csv`](./config/us/functions.csv)
  ([`docs/function_table.md`](./docs/function_table.md) says how it is made).
  Padding and data inside `.text` are left out.
- **What is matched:** a function written in C that objdiff finds byte-identical to
  the original. The build (`compile.py`) also checks the whole image's md5, so a
  function in C that does not match breaks the build.
- **Units:** one per source file in `src/`, plus one per 64 KB of `.text` for the
  functions no C file has yet.

The [project site](https://nojcc.github.io/mm3d-decomp/) and the progress badges above are
built from this one file (`pages.yml`, on every push to `main`), so they always agree with it and with
each other. The site also charts the report's history and lists every function with its status, and its
[code views](https://nojcc.github.io/mm3d-decomp/views) draw the call graph and the code that is left.
[`tools/site/build.py`](./tools/site/build.py) writes its data and [`site/`](./site) holds its pages
([`docs/build_pipeline.md`](./docs/build_pipeline.md#the-project-site) says how to run it).

On every push to `main`, [`progress.yml`](./.github/workflows/progress.yml) also uploads the report
as the `us_report` artifact, the form [decomp.fun](https://decomp.fun) reads.

CI re-derives the figures from the committed source tree and fails if the
committed report disagrees ([`docs/STYLE.md`](./docs/STYLE.md) covers naming).

## Contributing

Contributions are welcome. [`CONTRIBUTING.md`](./CONTRIBUTING.md) covers setup,
matching a function, naming one and the rules; [`docs/STYLE.md`](./docs/STYLE.md) covers
naming and file conventions, and [`REVIEWING.md`](./REVIEWING.md) is the checklist pull
requests are reviewed against. Open an issue to coordinate on something larger or to ask a
question.

## Legal

This repository contains no copyrighted Nintendo or Grezzo assets: no ROM, no
executable, no RomFS files. You must supply your own legally obtained dump. The
documentation records addresses, structure layouts and file formats observed in
the retail game for interoperability and research.

Trademarks of *The Legend of Zelda*, *Majora's Mask*, *Nintendo* and *Grezzo*
belong to their respective holders. This project is for preservation,
education and non-commercial research.

## License

The project's own work (the tools, the headers, the documentation and the
reconstructed C) is dedicated to the public domain under
[CC0 1.0](./LICENSE), as zeldaret's OoT3D and Majora's Mask projects are. No one
holds a copyright in it, and anyone may use it for any purpose without credit.

That covers only what this project wrote. *Majora's Mask 3D* itself (its code,
its data and its assets) is copyright Nintendo and Grezzo, and nothing here
grants any rights to it. This is an independent, unofficial reverse-engineering
project, not affiliated with, authorized by, or endorsed by Nintendo or Grezzo.

By contributing, you dedicate your contribution to the public domain under the
same CC0 1.0 terms.
