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
| C data | placed at its original address, a file's section at a time (data units, below) | placed by the linker |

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
section, `i.<name>`, with its literal pool. Objects go to `build/us/obj/`. Files under `src/sdk/` use RVCT 4.1
b1049 instead, with the same flags and `--fpu=softvfp`: Nintendo's SDK was built with 4.1 ([`sdk.md`](./sdk.md#the-compiler)).
Files under `src/sound/`, the sound library's, use 4.1 with the same flags alone
([`sdk.md`](./sdk.md#the-sound-librarys-setting)).

The compile is incremental. Beside each object is a stamp (`<object>.stamp`) holding the command
that built it and the SHA-1 of every file armcc read for it: the source, and each header its
`--depend` output lists. A build recompiles an object only when its stamp is missing, the command
differs, or one of those files is gone or has other contents. It compares contents rather than
times, so git checkouts, renaming `.git` and Docker's file sharing don't force rebuilds. An edit to
one actor file recompiles that file alone, and a change to a header every file includes
(`global.h` and what it pulls in) recompiles everything. `--depend` changes only the object's
`.comment` section (armcc's record of its command line), which never reaches the image. For a
build from nothing, run `python3 compile.py --clean` first.

### 2. Find each C function's address

`compile.py` reads each object's sections and symbols, and for every section that ends up in
the image:

- it is a function section (`i.*`) holding exactly one function, one of the file's data
  sections (`.data`, `.constdata`, `.conststring`, `.bss`; see [Data units](#data-units)), an
  inline function's static (`.data__ZZ...`, `.bss__ZZ...`; [Shared statics and static
  constructors](#shared-statics-and-static-constructors)) or the file's `.init_array`. Anything
  else stops the build;
- a function that `symbols/removed.csv` lists is not placed: armlink removed it from the game
  ([Functions the linker removed](#functions-the-linker-removed));
- the function's name gives its address, from `symbols/functions.csv`, or from the name itself
  if it is `FUN_<address>`. A C++ function's symbol is mangled
  (`_ZN14AnimPlayerList6UpdateEv`); the file's `mangled` column maps it to its row;
- the address must be a function entry in `config/us/functions.csv`;
- the section must be no larger than the original piece (the function, its pool and any
  padding up to the next function). If it fits, nothing else moves.

`python3 compile.py --objects` stops here. A `NON_MATCHING` context function is checked for its
name only, not its size ([NON_MATCHING context](#non_matching-context)). It needs no `code.bin`,
which is how CI checks the C on every pull request.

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
`arm-none-eabi-objcopy -O binary` writes `build/us/code.bin`. Then `compile.py` does the two things
armlink did to the game that GNU `ld` does not:

- **`--branchnop`** (armlink's default): a branch to the next instruction becomes a NOP.
- **`--inline`** ([Linker inlining](#linker-inlining)): a call to a one-instruction function
  becomes that instruction.

### 5. Check

Each placed piece is compared with the original at its address: every C function must fill its
piece exactly and have the original's bytes, and every C data section (other than `.bss`) must
have the original's bytes. The image must be the original's size. Then the md5 of
`build/us/code.bin` must equal `config/checksum.md5`. If any of this fails, `compile.py` names each
piece whose bytes differ, with the offset, and exits with an error.

## Data units

armcc puts a file's data in sections of its own, not in the function sections, and
`--split_sections` does not split them the way it splits functions:

- every object the file **references**, static or global, file scope or function scope, goes in one
  `.data` (initialised), one `.constdata` (`const`) or one `.bss` (zeroed) of that file, and the
  code reaches it as that section's address plus an offset (`ldr r1, =.data` then
  `strh r0, [r1, #20]`);
- zeroed objects of 4 bytes or less go in `.data`, not `.bss`;
- `--data-reorder` orders the block: small objects by ascending size, ties in declaration order,
  then larger aggregates in declaration order;
- a **static** nothing references is dropped; a **global** nothing in the file references gets a
  section of its own, with the same name.

These rules were measured with probe files and on the image: of the 90 compiled mm `.data`
sections with two or more objects found in `code.bin`, 85 lie in one block of the game.

`compile.py` places each such section where its objects are in the game:

1. `symbols/data.csv` names each object at its address. A file's own data has the source path
   without its suffix in the `unit` column (`0066abf4,sPrimColor,src/game/z_effect_soft_sprite_old_init`),
   so two files' statics of the same name do not clash; two function-local statics of the same
   name in one file are listed once each, in address order. Globals with no unit are the
   addresses of data no C file defines yet.
2. Each named object in a section gives the section's address (its address less its offset in
   the section). They must all agree, the section must fall in its segment (`.rodata`
   `0x61D000`-`0x64B000` for `.constdata`, `.data` `0x64B000`-`0x6B1000`, `.bss`
   `0x6B1000`-`0x7CE934`, [`versions.md`](./versions.md)) and it must not overlap a function or
   another section.
3. `.data` and `.constdata` replace the original bytes there, like a function, and are checked
   the same way. `.bss` has no bytes in the image: it is linked at its address past the image's end
   (`NOLOAD`), so the code's references resolve, and is checked for its place only (in `.bss`,
   overlapping nothing else placed). Its size cannot be checked against the game.

An object can have two `.data` sections: armcc gives an array that only another static's initialiser
points to, such as `sJntSphElementsInit`, one of its own. A linker script cannot tell two sections of
one name apart, so `compile.py` links such an object from a copy in `build/us/link/` whose sections
are named after their addresses. The compiled object itself does not change.

`compile.py` prints the data it placed (`placed N C data sections (B bytes: I initialised, Z .bss)`).

A file's static section holds only the statics its C uses: armcc drops a static nothing refers
to. So a static whose offset in the game's section depends on statics only unported functions use
cannot be placed until those functions are in the file ([`blocked_on_build.md`](./blocked_on_build.md)).

### Shared statics and static constructors

Two more kinds of data section come from C++ ([`compiler.md`](./compiler.md#function-local-statics)):

- **An inline function's static** (a singleton's getter, an identity matrix) has COMDAT sections of its own,
  `.data__ZZ<mangled name>` and `.bss__ZZ<mangled name>`, in every object that calls the function. Its
  objects (the guard `_ZGVZ...` and the static `_ZZ...`) are named in `symbols/data.csv` with no unit.
  `compile.py` places one copy of each group, the one from the object `code.ld` names first, since `ld` keeps
  the first copy it reads and discards the rest; every copy must agree on the address and size. `.data__ZZ`
  is checked like `.data`.
- **A file's static constructor** (`__sti___<n>_<file>_<hash>`, for a file-scope object built by a
  constructor) is a function like any other, named in `symbols/functions.csv`. The file's `.init_array`
  holds one pointer to it; `compile.py` places that word at the entry of the game's static-constructor
  table (`0x64AAE8` to `0x64AD28`, self-relative words) that points to the function, links with
  `--target1-rel` so `ld` writes it self-relative (armcc relocates it with `R_ARM_TARGET1`), and checks it
  like `.data`.
- **A class's vtable** is a COMDAT group too, `.constdata__ZTV<class>`, emitted only by the file that
  defines the class's key function (its first virtual function that is not inline, usually the destructor).
  `_ZTV<class>` is named in `symbols/data.csv` with no unit, at the vtable's two header words, and the group
  is placed and checked like an inline function's static. Each slot is a relocation to the virtual function,
  resolved by its mangled name in `symbols/functions.csv`. A slot the game has as 0 is a virtual armlink
  removed with `--vfe`, because no call through that slot reaches it: `symbols/vtable_zeros.csv` names it
  with the vtable and the evidence, `code.ld` gives it address 0, and placed code that calls it stops the
  build. A virtual destructor makes armcc emit a deleting destructor (`D0`) as well; when the game's slot for
  it is 0, it is listed there too, and its section is discarded rather than placed. A destructor's base-object name (`D2`) is a zero-size alias of the complete destructor (`D1`) in
  the same section, and the section is placed under `D1`'s name.

## NON_MATCHING context

Every file is compiled with `-DNON_MATCHING` into `build/us/obj/`. C kept under
`#ifdef NON_MATCHING` ([`STYLE.md`](./STYLE.md)) is the file's **context**: it is right but does
not match yet. It is compiled with its file because Grezzo compiled the whole file:

- its statics are referenced, so armcc keeps them in the file's data block, and the block lays
  out as the game's (see the rules above: a static nothing references is dropped, and the code
  reaches every static as the block's base plus an offset);
- its calls are there, so a helper with a second caller is not inlined into the first.

A file that has such C is also compiled without it, into `build/us/obj_plain/`. The functions
only the first object defines are its context functions. `code.ld` links each one `NOLOAD` at its
address, so calls to it resolve to the right place, and nothing of it reaches the image: the base
piece under it keeps the original bytes (`arm-none-eabi-ld --no-check-sections`, since that
piece and the context function overlap; `compile.py` checks that no placed pieces overlap).
objdiff never sees it: its unit's target has only the placed functions.

`python3 compile.py --context-deps` compares the two objects of each such file and lists every
placed function whose bytes differ without the context: its statics move (data), or it compiles
differently, usually an inlining (code). `tools/check.py` runs it as the `context` check; it is a
list, not a gate.

Only placed C functions count toward code progress: `tools/checks/code_progress.py` checks that
the report's matched code equals the code size of exactly the functions in `code.ld`'s `.c_`
pieces.

## Functions the linker removed

armlink removes a section nothing refers to (its default `--remove`). A function that the
compiler inlined into every caller in its own file, and that no other file calls, has no copy in
the game. The C still defines it, as zeldaret/mm does, and armcc still emits it, so the build
must not place it: `symbols/removed.csv` lists each such function with the evidence that the game
has no copy (no candidate from `tools/near_match.py`, or no call left). `compile.py` drops its
section (`/DISCARD/` in `code.ld`) and stops if placed code still calls it, unless the call is
inlined by the linker (next section).

## Linker inlining

The game was linked with armlink's `--inline`: a `BL` to a function whose code is one instruction
and a return is replaced by that instruction (a `NOP`, `mov r0, r0`, if the function is only
`bx lr`). MM3D's `Lib_SegmentedToVirtual` returns its argument, so every call to it is a NOP in
the game. armcc emits the `BL`, so the object is one word off from the game at each call.

`compile.py` emulates it, for one-instruction functions only (`linker_inline`):

- **Which functions:** a C function whose compiled code is `bx lr` alone, or one unconditional
  instruction that does not touch `pc`, `sp` or `lr` followed by `bx lr` (`leaf_instruction`; an
  `ldm` or `stm` only without writeback, as in `UnkEncodedString`'s three-word constructor, whose
  `stm r0, {r1, r2, r3}` is in place of its calls, at 0x607BC0 for one);
  and a function of the original image named in `symbols/functions.csv` whose code is. A named
  function that is not a table entry is read from its address: `Collider_DestroyCylinder`
  (`mov r0, #1`, `bx lr`, at 0x2969E4) follows a function whose tail branch to it `--branchnop`
  made a NOP, so the function table reads the two as one piece. `FUN_00466b88` (candidate `ObjMilkBin_Destroy`)'s call to it
  is the game's `mov r0, #1`.
- **Which calls:** an unconditional `BL` in a placed C function, relocated to such a function,
  is overwritten with its instruction after the link. A conditional `BL` is left as it is.
- **The callee:** if the game has no copy (every call inlined, so `--remove` dropped it) it is in
  `symbols/removed.csv`, and `code.ld` gives it a placeholder address so the `BL` links before
  it is overwritten.
- **Checked like everything else:** the result goes through the per-piece check and the md5,
  so a wrong instruction fails the build: making `Lib_SegmentedToVirtual` return `ptr + 1`
  (`add r0, r0, #1` in place of the NOP) fails the four functions that call it.
- **objdiff:** the target objects put the call back (`bl Lib_SegmentedToVirtual`) at each
  inlined site, so a function scores against its compiled object like any other.

`compile.py` prints the number of calls it inlined. The four `SubS_` path functions
(`SubS_CopyPointFromPath`, `SubS_CopyPointFromPathList`, `SubS_CopyPointFromPathCheckBounds`,
`SubS_GetDistSqAndOrientPath`) confirm it: each matches with its call inlined.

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

A target whose assembly text is unchanged since the last `--setup`, with its object present, is
not assembled again; the others are assembled in parallel.

`tools/progress.sh` runs `--setup`, then `objdiff-cli report generate`, and writes
`progress/report.json`. Contributors commit that report with their C.

## Checks, hooks and CI

`tools/check.py` runs every check the project has: formatting and lint (clang-format, ruff,
shellcheck, pinned in `docker/requirements.txt`), the tests, the leak guard, the report checks,
the site's data, `compile.py --objects` with and without `-DNON_MATCHING`, and, when you have the
game, the full build, `no_game_bytes.py`, the generated files' `--check`s (source locations, code
layout, runtime library, progress categories) and a fresh progress report compared with the
committed one. [`CONTRIBUTING.md`](../CONTRIBUTING.md#checks) lists them.

- **Git hooks** (`.githooks/`, installed by `sh tools/install_hooks.sh`): pre-commit runs the
  formatting and lint checks, and `tools/checks/matched_kept.py` against HEAD's
  `config/us/matched.csv` (a function matched at HEAD that the latest build no longer places stops
  the commit; otherwise the list is rewritten from `build/us/code.ld` and staged). Pre-push runs
  all of them in the build image, on a clean tree. A
  push that changes only files the game build does not read (`docs/` but for the three generated
  pages, `site/`, `tools/site/`, `.github/`, `.githooks/`, `tests/`, `README.md`, `CONTRIBUTING.md`,
  `LICENSE`, `.gitignore`) skips `objects`, `context`, `build`, `matched`, `names`, `locations` and `report-fresh`; the rest,
  the leak guards included, still run. A push that changes `site/` or `tools/site/` then runs the
  site's own checks. Any other file, or a base the remote does not have here,
  runs every check.
- **CI** (`.github/workflows/pr.yml`) never sees the game. On every pull request and push it
  installs the pinned tools and runs `tools/check.py`, where the five checks that need the game
  (`build`, `matched`, `game-bytes`, `locations`, `report-fresh`) skip; a second job downloads the compiler
  and runs the `objects` check, and a third runs the site's own checks.
- **Not checked in CI:** the staleness checks of the runtime-library page
  (`tools/runtime_library.py --check`) and the progress categories
  (`tools/progress_categories.py --check`) read `code.bin`, so they run locally and in the
  pre-push hook, and are skipped in CI. A pull request that leaves them stale passes CI.
- **Branch protection:** contributors' changes reach `main` through pull requests, and both CI
  jobs (`checks`, `c-objects`) must pass before one merges. The maintainer bypasses it and pushes
  to `main` directly, after the pre-push hook; CI then runs on the push, and the README's CI badge
  shows its result.
- On a push to `main`, `progress.yml` uploads the report for decomp.fun, and `pages.yml`
  publishes the site and the badges from it, and again every six hours for the milestones, which come from
  Linear (the `LINEAR_API_KEY` secret). Its last job purges GitHub's proxied
  copies of the two badge images, which can otherwise stay stale for an hour or more after they
  expire. A copy that is still old after that is a warning, not a failure.

## The project site

`tools/site/build.py` writes the site's data from the committed report and the generated tables
(`config/us/`, `symbols/`), and the README's badges. `site/` turns it into static pages with React
Router, TypeScript and Tailwind. The shape of the data is defined once, in `site/app/data/schema.ts`;
the build stops if the data does not fit it.

```sh
cd site
npm ci                  # once, with Node 22.22 or later
npm run data            # the data and badges
npm run milestones      # optional: the milestones, with LINEAR_API_KEY in the repository's .env
npm run dev             # the site while working on it
npm run build && npm run preview   # the site as it is published, at http://127.0.0.1:4173/mm3d-decomp/
npm run check           # every check; the browser tests need `npx playwright install chromium` once
```
