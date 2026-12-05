# The build pipeline

How `python3 compile.py` turns the C in `src/` and your own `code.bin` into a checked copy of
USA 1.1's executable, and how the progress report is made from it. Addresses are USA 1.1.

```
src/**/*.cpp ──armcc 5.04 b82 (wibo)──> build/us/obj/*.o ─┐
                                                          ├─> code.ld ──arm-none-eabi-ld──> code.elf
orig/us/code.bin ──.incbin of every byte not C──> base.o ─┘                                    │
                                                              objcopy -O binary <──────────────┘
                                                                    │
                                                    build/us/code.bin ──md5──> config/checksum.md5
```

## The idea: splice, don't rebuild

The executable is loaded at `0x100000` and is `0x5B1000` bytes: `.text` (`0x100000` to
`0x61D000`), then read-only and initialised data (`config/versions.json`). The build
**splices** each matched C function into a copy of the original image at the function's own
address. Every byte that is not C comes from your `code.bin`, through `.incbin`, at build time.
The md5 of the result must equal the original's.

Ocarina of Time 3D's project ([zeldaret/oot3d](https://github.com/zeldaret/oot3d)) rebuilds
instead: it disassembles the whole executable into assembly, keeps every unmatched function as
`GLOBAL_ASM`, and relinks everything with armlink and a scatter file. This project started out
planning the same, and changed course:

| | Splice (this project) | Full rebuild (OoT3D) |
|---|---|---|
| Disassembler | none | `n3dsdisasm`, plus fix-up scripts |
| Generated files | one `.s` of `.incbin` lines | about 12,000 `.s` files |
| Linker | GNU `ld`, one section per piece | armlink scatter file, one region per function |
| Build time | seconds | longer: every function is reassembled and relinked |
| A function can | only stay at its address, at most its original size | move and change size, once everything is relinkable |
| C data | not placed yet: declared `extern`, at its original address | placed by the linker |

The splice build gives up the ability to move code and data. A matching decompilation doesn't
need that until it is nearly complete. If the project ever needs a relinkable build (for a
`NON_MATCHING` build, or mods), it can switch then, keeping the same C.

## Inputs

| Input | Committed | What it gives |
|---|---|---|
| `src/**/*.c`, `*.cpp` | yes | the matched C |
| `include/` | yes | structures, prototypes, types |
| `config/us/functions.csv` | yes | every function's address, size, Thumb flag and kind ([`function_table.md`](./function_table.md)) |
| `symbols/functions.csv`, `symbols/data.csv` | yes | names to addresses |
| `config/checksum.md5` | yes | the md5 the result must have |
| `orig/us/code.bin` | **no**: your copy, from `tools/extract_code.py` | every byte that is not C |
| `tools_cache/armcc/` | **no**: from `tools/setup_toolchain.sh` | the compiler |

## Step by step

### 1. Compile

Every `.c` and `.cpp` file under `src/` is compiled separately with armcc 5.04 build 82, run
under [wibo](https://github.com/decompals/wibo), with the flags in `compile.py` (`CFLAGS`,
explained in [`compiler.md`](./compiler.md)). `--split_sections` puts each function in its own
section, `i.<name>`, with its literal pool. Objects go to `build/us/obj/`.

### 2. Find each C function's address

`compile.py` reads each object's sections and symbols, and for every section that ends up in
the image:

- it must be a function section (`i.*`) holding exactly one function. A data section stops the
  build, because C data is not placed yet: declare it `extern` and name its address in
  `symbols/data.csv`;
- the function's name gives its address, from `symbols/functions.csv`, or from the name itself
  if it is `FUN_<address>`. A C++ function's symbol is mangled
  (`_ZN14AnimPlayerList6UpdateEv`); the file's `mangled` column maps it to its row;
- the address must be a function entry in `config/us/functions.csv`;
- the section must be no larger than the original piece (the function, its pool and any
  padding up to the next function). If it fits, nothing else moves.

`python3 compile.py --objects` stops here. `python3 compile.py --non-matching` does the same with
`-DNON_MATCHING`, into `build/us/obj_nonmatching/`, without the size check: it shows that C kept
under `#ifdef NON_MATCHING` ([`STYLE.md`](./STYLE.md)) still compiles and names real functions.
That C is never placed. It needs no `code.bin`, which is how CI checks the C
on every pull request.

### 3. Write the rest of the image and the linker script

- **`build/us/base.s`** has one section per stretch of the image that no C function covers:
  `.incbin` of that byte range of `orig/us/code.bin`.
- **`build/us/code.ld`** pins every piece, C or original, at its address
  (`.c_<address>` and `.b_<address>` output sections), and drops sections that never reach
  the image (exception tables, debug information).
- Every name the placed C refers to but does not define becomes an **absolute symbol** in
  `code.ld` (names referred to only from sections that never reach the image, like a class's
  type info in the `--vfe` call records, are left out):
  functions from `symbols/functions.csv` (with the Thumb bit set for Thumb functions), globals
  from `symbols/data.csv`, source-location strings from `symbols/source_locations.csv`
  ([`source_file_attribution.md`](./source_file_attribution.md)), or the address in a
  `FUN_`/`DAT_` name. A name with no address
  stops the build. So a call from C to a function still in the original image links to that
  function's real address.

When a C function is shorter than its piece, the stretch after it (usually the original
literal pool and padding) comes from the original image like any other.

### 4. Link

`arm-none-eabi-as` assembles `base.s`, `arm-none-eabi-ld` links everything by `code.ld`, and
`arm-none-eabi-objcopy -O binary` writes `build/us/code.bin`.

### 5. Check

The md5 of `build/us/code.bin` must equal `config/checksum.md5`. If it does not, `compile.py`
names each C function whose bytes differ from the original, with the offset and the first
differing word, and exits with an error.

The md5 proves that each C function compiles to exactly the bytes at its address. objdiff (below)
is the second check: it compares each function at its exact size, so the report counts a
function only when all of it is C.

## Docker

The build runs in the `mm3d-build` image (`docker/Dockerfile`, Ubuntu 24.04 for `linux/amd64`),
so it behaves the same on every platform. `compile.py` checks whether wibo and the ARM binutils
are on the path, and if not, re-runs itself through `tools/docker-build.sh`, which mounts the
checkout at `/src`.

- The image holds tools only, each pinned by version and sha256: wibo, objdiff-cli, ctrtool and
  GNU ARM binutils.
- The compiler is not in the image. `tools/setup_toolchain.sh` downloads the decomp community's
  public archive of armcc builds (`decompme/compilers`), checks its sha256, and unpacks it into
  `tools_cache/`, inside the checkout and gitignored.
- Your `code.bin` stays in `orig/us/`, also gitignored. Nothing from the game or the compiler is
  ever committed or stored in an image.

## objdiff and the progress report

`python3 compile.py --setup` builds as above, then writes objdiff's inputs (`tools/targets.py`):

- **Target objects**, generated from your `code.bin` into `build/us/` and never committed. Each
  function gets its own `i.<name>` section and a symbol sized as armcc sizes it
  ([`function_table.md`](./function_table.md#code-size)). Branches to other functions and
  pool words that point into the image become relocations by name, so they compare like
  armcc's own output.
- **Units:** one per source file in `src/`, whose base object is the compiled C, and one per
  64 KB of `.text` and category for the functions no C file defines yet. Those have a target and
  no base, so they count as unmatched. Padding and data pieces are left out.
- **Categories:** `game`, `runtime` (ARM's runtime library) and `sdk` (Nintendo's SDK), from
  `config/us/progress_categories.csv` (`tools/progress_categories.py`;
  [`runtime_library.md`](./runtime_library.md), [`sdk.md`](./sdk.md)). Unmatched library and
  SDK functions go in units of their own (`asm/runtime/`, `asm/sdk/`), so the `game` category,
  which the site and badge show, counts only Grezzo's code.
- **`objdiff.json`**, committed, lists the units.

`tools/progress.sh` runs `--setup`, then `objdiff-cli report generate`, and writes
`progress/report.json`. Contributors commit that report with their C.

## Checks, hooks and CI

`tools/check.py` runs every check the project has: formatting and lint (clang-format, ruff,
shellcheck, pinned in `docker/requirements.txt`), the tests, the leak guard, the report checks,
the site build, `compile.py --objects` with and without `-DNON_MATCHING`, and, when you have the
game, the full build, `no_game_bytes.py`, the generated files' `--check`s (source locations, code
layout, runtime library, progress categories) and a fresh progress report compared with the
committed one. [`CONTRIBUTING.md`](../CONTRIBUTING.md#checks) lists them.

- **Git hooks** (`.githooks/`, installed by `sh tools/install_hooks.sh`): pre-commit runs the
  formatting and lint checks, pre-push runs all of them in the build image, on a clean tree.
- **CI** (`.github/workflows/pr.yml`) never sees the game. On every pull request and push it
  installs the pinned tools and runs `tools/check.py`, where the four checks that need the game
  (`build`, `game-bytes`, `locations`, `report-fresh`) skip; a second job downloads the compiler
  and runs the `objects` check.
- **Not checked in CI:** the staleness checks of the runtime-library page
  (`tools/runtime_library.py --check`) and the progress categories
  (`tools/progress_categories.py --check`) read `code.bin`, so they run locally and in the
  pre-push hook, and are skipped in CI. A pull request that leaves them stale passes CI.
- **Branch protection:** `main` takes changes only through pull requests, and both CI jobs
  (`checks`, `c-objects`) must pass before one merges. Only the maintainer can bypass it.
- On a push to `main`, `progress.yml` uploads the report for decomp.dev, and `pages.yml`
  publishes the site and the badge from it.
