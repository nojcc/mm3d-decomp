# Contributing to mm3d-decomp

This is a **matching decompilation** of *The Legend of Zelda: Majora's Mask 3D* (Nintendo
3DS, 2015, Grezzo / Nintendo): C that ARM's compiler, with Grezzo's settings, turns back into
the exact bytes of the retail USA 1.1 executable. A function counts as decompiled only when it
does. Alongside the C, the project names the game's functions and structures, each name backed
by evidence.

> Contributions are welcome: matched functions, names, structures, docs and tools. Small
> functions make good first contributions (§4). Open an issue to coordinate on something
> larger or to ask a question. By submitting a contribution you dedicate it to the public
> domain under the project's [CC0 1.0](./LICENSE) terms.

---

## 1. How the project works

- **The build** (`compile.py`) compiles every file in `src/` with armcc 5.04 build 82
  ([`docs/compiler.md`](./docs/compiler.md)), or RVCT 4.1 for the SDK's in `src/sdk/` and
  the sound library's in `src/sound/` ([`docs/sdk.md`](./docs/sdk.md#the-compiler)), puts each C function back at its address in your
  own copy of the game's `code.bin`, and checks the md5 of the result
  ([`docs/build_pipeline.md`](./docs/build_pipeline.md) has the details). If a C function is not
  byte-identical to the original, the md5 fails. Nothing from the game is in the repository:
  every byte that is not C comes from your copy at build time.
- **Progress** is measured by [objdiff](https://github.com/encounter/objdiff): the share of the
  game's code, in bytes, that is matched C. You regenerate the report (`tools/progress.sh`)
  and commit it with your C; CI checks it against the source tree, and the
  [project site](https://nojcc.github.io/mm3d-decomp/) and README badge are built from it.
- **The engine is shared.** MM3D descends from the N64 *Majora's Mask*
  ([zeldaret/mm](https://github.com/zeldaret/mm)) and shares its engine with *Ocarina of Time 3D*
  ([zeldaret/oot3d](https://github.com/zeldaret/oot3d)). Both are decompiled, under CC0. A
  function they have in C is often the same code here, sometimes over a different struct
  layout. Most matches so far started that way ([`docs/oot3d_shared.md`](./docs/oot3d_shared.md)).
  Grezzo's own C++, with no counterpart in either, is worked from its classes' vtables
  ([`docs/grezzo_classes.md`](./docs/grezzo_classes.md)).
- **Names** follow the zeldaret projects. Where a name comes from, and the conventions for
  files, headers and symbols, are in [`docs/STYLE.md`](./docs/STYLE.md).

---

## 2. One-time setup

You need Docker, Python 3 and git, and your own legally dumped and decrypted copy of the game
(USA, version 1.1 / "Rev 1"; a GodMode9 decrypted `.3ds`, or a decrypted `.cia`).

```bash
# 1. Extract the executable into orig/us/ (gitignored). It checks the hashes
#    and says which version you have.
python3 tools/extract_code.py "<your USA 1.1 dump>.3ds" orig/us

# 2. Fetch the compiler into tools_cache/ (gitignored), from the community's
#    public compiler archive.
sh tools/setup_toolchain.sh

# 3. Build and check. The first run builds the Docker image (mm3d-build).
python3 compile.py

# 4. Install the git hooks: formatting and lint before each commit, every
#    check before each push.
sh tools/install_hooks.sh
```

The build's last line should print `build/us/code.bin: OK`. Builds run in Docker on every
platform; `compile.py` starts the container itself when it is not already inside one.

For reading code, Ghidra 12 with `tools/ghidra/analyze.sh v11` gives you a project with the
function list ([README → Setup](./README.md#setup)). To view a matched function next to the
original instruction by instruction, install [objdiff](https://github.com/encounter/objdiff) and
open the repository folder after `python3 compile.py --setup`.

---

## 3. Repository layout

| Path | What it is |
|---|---|
| `src/game/*.cpp` | the matched C, one file per original source file ([`src/README.md`](./src/README.md)) |
| `include/` | `z3D*.h` (structures, one header per subsystem), `functions.h`, `variables.h`, `types.h`, `macros.h` |
| `symbols/functions.csv`, `symbols/data.csv`, `symbols/removed.csv` | names of functions and data (`vaddr,name`, and the defining file for a file's own data); functions the linker removed |
| `config/us/functions.csv` | every function's address and size (generated, [`docs/function_table.md`](./docs/function_table.md)) |
| `progress/report.json` | the committed progress report |
| `docs/` | evidence for names and layouts, per subsystem; build docs (`build_pipeline.md`, `compiler.md`, `versions.md`) |
| `tools/` | the build's helpers, checks, Ghidra scripts and the site's data |
| `site/` | the project site ([how to run it](./docs/build_pipeline.md#the-project-site)) |
| `tests/` | the test suite CI runs |
| `orig/`, `build/`, `tools_cache/` | your game files, build output and the compiler (all gitignored) |

---

## 4. Matching a function

### Step 1. Pick a target

- **A function zeldaret already has.** Find its counterpart in zeldaret/oot3d or zeldaret/mm
  (same calls, constants and control flow) and start from their C. Many compile unchanged;
  others need only MM3D's struct offsets in `include/`.
- **Let the tool find them.** `tools/near_match.py` compiles C (yours, or a zeldaret file) and
  compares every function in it with every MM3D function of similar size, ignoring what a struct
  layout or an address changes:

  ```bash
  # a copy of zeldaret/mm's file, inside the checkout (the container sees only the checkout)
  tools/docker-build.sh python3 tools/near_match.py -I build/mm/include build/mm/sys_math3d.c
  ```

  `exact` means the C already compiles to that function; a ratio near 1.0 means it is the same
  code, probably over different offsets. `--unnamed` keeps only functions with no name yet.
- **A small function** near one that is already matched, or a callee of one. The
  [functions page](https://nojcc.github.io/mm3d-decomp/functions.html) lists every function
  with its size and status.

### Step 2. Write it

- Put it in the right `src/game/` file (create it if needed, as [`src/README.md`](./src/README.md)
  says), under the name in `symbols/functions.csv`. Name it there first if it has no name yet,
  or write it as `FUN_<address>`.
- Add the prototype to `include/functions.h`, and any structure fields it reads to
  its subsystem's `include/z3D<subsystem>.h` with their offsets.
- `src/game/unsorted/` holds placeholder matches written from byte shapes: small `FUN_`
  functions whose source file and class are unknown, grouped by shape, or by what they evidently
  do when the code shows it (the singleton or class they all call, named in the file's header
  comment, as `sfx_mgr_wrappers.cpp`). When a function's real
  source file or class is ported, move the function there, and replace its raw offset casts
  (`*(u32*)((char*)self + 8)`) with named fields, `unk_<offset>` where the name is unknown
  ([`docs/STYLE.md`](./docs/STYLE.md)).
  Adding to them follows rule 7 of [section 6](#6-rules): no bulk generation.
- If the C comes from zeldaret, add the credit comment ([`docs/STYLE.md`](./docs/STYLE.md)).
- Porting from zeldaret/mm, check the timing first. The N64 game runs at 20 frames a second
  and MM3D at 30, so a frame count in mm's C is about 1.5 times as many frames in MM3D, and a
  per-frame step about two thirds as large. When a port differs from the game only in a
  constant, scale mm's first:

  | Function | mm | MM3D |
  |---|---|---|
  | `EnTrt_NodOff` | timer 20 | 30 |
  | `EnBaguo_PostDetonation` | 26 frames and up | past 38 |
  | `OceffSpot_GrowCylinder` | steps 0.05 a frame, waits 60 | steps 1/30, waits 90 |
  | `EnSyatekiDekunuts_WaitToStart` | waits 20 | waits 30 |
  | `EnRd_SetupStunned` | stunned 600 | 900 |
  | `EnFirefly_Rebound` | flies off 150 | 225 |
  | `EnPp_StunnedOrFrozen` | ice 60 | 90 |
  | `func_80B84F20` (BgDblueWaterfall) | 58 frames and up, alpha steps 5 | past 86, steps 3 |
  | `EffZoraband_MikauFadeOut` | alpha steps 25 | steps 17 |
  | `ObjRotlift_Update` | turns 200 a frame | 133 |
  | `func_808B0358` (EnAm) | hop speed 6, explodeTimer 3 | 4, 5 |

  It is about 1.5, not exactly: rounding differs (26 to 38, not 39), and a count that is not a
  duration does not follow it (`EnTrt_NodOff`'s 3 is 6 in MM3D, and the eye index it tests
  against is 3 where mm's is 2).

  Where the game scales a float at run time (two multiplies, by 2.0f and then by 1/3,
  `0x3EAAAAAB`), write it as one expression, `x * 2.0f / 3.0f` (as `Math_StepToF` does). The
  fast floating-point mode turns `/ 3.0f` into a multiply by 1/3, giving the game's two
  multiplies. Grouping `2.0f / 3.0f`, as in `x *= 2.0f / 3.0f`, folds to one constant and
  does not match.

### Step 3. Match it

```bash
python3 compile.py
```

It stops with the function's name if the C does not fit its slot, and on an md5 mismatch it
lists each function that differs, with the first differing word. For an instruction-level diff,
run `python3 compile.py --setup` and open the project in objdiff.

What armcc 5.04 does differently from what you might expect:

- A plain `int` bit-field is unsigned; write `int32_t` (or `s32`) for a signed one.
- `memset(p, 0, n)` becomes a call to `__aeabi_memclr`.
- `sqrtf` is an intrinsic: `functions.h` maps it to `__sqrtf`.
- A `static` function that is only called from one place is usually inlined, and then emits no
  code of its own. Use this for helpers the original inlined (`sys_math3d.cpp` does).
- Anonymous structs and unions need `#pragma anon_unions`.

If the C is right but will not match yet, commit it under `#ifdef NON_MATCHING` with a comment
saying what differs ([`docs/STYLE.md`](./docs/STYLE.md#functions-that-do-not-match-yet-non_matching)).
An assert or allocation that passes a file and line passes a `LOC_` symbol, not a string
([`docs/STYLE.md`](./docs/STYLE.md#source-location-strings)).

### Step 4. Record it

In the same commit:

- the C, and any header and `symbols/` changes;
- the evidence: for C from zeldaret, a row in [`docs/oot3d_shared.md`](./docs/oot3d_shared.md)
  (address, and what the match shows, such as a struct offset); otherwise the subsystem's
  doc under `docs/`;
- the regenerated report: `tools/progress.sh`, then commit `progress/report.json`,
  `objdiff.json` and `config/us/matched.csv` (the pre-commit hook rewrites and stages the last).

---

## 5. Naming without matching

A function can be named before anyone writes it in C, if the evidence holds:

1. **Find it.** Decompile it in Ghidra, by address:

   ```bash
   MM3D_DECOMP_OUT=$PWD/build/decomp DECOMP_TARGETS=0x0022a4c8 \
     analyzeHeadless build/ghidra-v11 mm3d_v11 -process code.bin -noanalysis \
       -scriptPath tools -postScript DumpDecomp.py
   ```

2. **Align it** with its N64 counterpart in zeldaret/mm: calls, constants, struct offsets and
   control flow, point for point. [`docs/player_port.md`](./docs/player_port.md) ("Role pinned")
   shows the level of evidence expected. The game's assert strings, which name source files,
   place a function in its file ([`docs/source_file_attribution.md`](./docs/source_file_attribution.md)).
3. **Confirm it** in the running game where you can, and record what you did and saw.
4. **Record it:** the name in `symbols/functions.csv` (sorted by address), fields in
   `include/z3D<subsystem>.h`, the evidence in the subsystem's doc, and the step in
   [`docs/re-frontier.md`](./docs/re-frontier.md) if there is one.

---

## 6. Rules

1. **Evidence before names.** Every name must be backed by a doc that says how it was found.
   Until then, use `FUN_<address>`, `DAT_<address>` or `unk_<offset>`. A wrong name costs more
   than a missing one. A byte match is evidence only when the code shape is unambiguous; an
   ambiguous match needs independent evidence ([`docs/STYLE.md`](./docs/STYLE.md)), which the
   `names` check (`tools/checks/name_evidence.py`) enforces. Until it turns up, the function is
   `FUN_<address>` and its counterpart stays in the `candidate` and `candidate_evidence` columns
   of `symbols/functions.csv`, so the name can be restored. zeldaret/3ds_sdk may supply candidate
   names only, never full names: it is almost all declarations, with no code to compare.
2. **No game data.** Never commit the game, `code.bin`, the exheader, RomFS files, extracted
   assets, the compiler, or build output. `.gitignore` covers the usual paths; check
   `git status` before you commit.
3. **Regenerate, don't type.** The progress report, `objdiff.json` and the function table come
   from the tools. Rerun them instead of editing them.
4. **Say what is not known.** Mark partial findings as partial ("read, not run"). A row in
   `config/us/match_attempts.csv` is one function that was opened and disassembled, with what stopped it in
   particulars (the type and offsets, the call, the instruction); a list of functions is never logged from one
   look. Say a list is done, or files are formatted, only after checking it.
5. **One focused change per commit**, with a short subject that says what changed, for example
   `Match 13 functions from the N64 sys_math3d.c`.
6. **Natural C, starting from zeldaret/mm.** zeldaret/mm is the match for the N64 build
   (IDO), not MM3D's source: Grezzo edited the code when they ported it. A match is committed
   if it is natural C/C++ that a programmer would write:
   - **Start from mm.** Anything zeldaret/mm's own source does is natural: `Actor*` to
     `EnXxx*` downcasts (`EnXxx* this = (EnXxx*)thisx;`), command structs read from script
     bytes (`MsgScript*`/`ScheduleScript*` cast to the command's struct), `void*` instances
     cast to their type (`TransitionFade* this = (TransitionFade*)thisx;`) and mm's
     `PlayState* play = play2;` alias. Cast as mm casts, with `this` renamed `self`.
   - **A function may take play as `play2`** with mm's alias if every call that takes play whole
     gets `play2` and fields are read through `play`. When mm's own version of that function has
     the alias, passing `play` in every call is consistent too, and so is using the names exactly
     as mm does. Mixing the two call by call to fit the game's bytes is steering.
   - **The same goes for `thisx` and `self`.** When mm's function takes `Actor* thisx`, calls that
     take the whole actor may take `thisx` while fields are read and written through `self`, if
     it is the same throughout the function. Using the two names exactly as mm does is fine too.
     When mm's function takes the typed actor, there is no `thisx`.
   - **Grezzo's edits are allowed.** Where MM3D's code differs from mm's, write what MM3D
     does, in a form a programmer would write: a reversed comparison, a changed constant, an
     added or dropped term, a different call. Each difference from mm is noted in the file's
     header (the function, what mm has, what MM3D has).
   - **What the port needs** to sit in this repository is allowed too: MM3D's struct layouts
     and constants in the owning header, one declaration per thing in its owning header, and
     MM3D's extra call arguments (`include/functions.h` lists them).
   - **Steering** is not accepted: a contrived form added only to change the generated code.
     Examples are a dummy variable, a meaningless cast, a reordering or split with no other
     reason, `volatile`, a union, a dead store, a constant held in a variable, identical
     `if`/`else` arms, a backward `goto`, or a local `extern` or side header. The test is
     whether the form has a reason other than codegen; a Grezzo edit has one (the game does
     something different), a steer does not. A function that matches only by steering is
     committed under `#ifdef NON_MATCHING` with its clean form, or not at all. A getter or helper
     that mm does not have stays only if the game shows it (a copy, or a call the linker
     replaced), if at least three placed functions need the same one, unchanged, to match, or if
     it is called from two or more places in the same file, or in the same actor's files, so it
     saves repeating code. One that passes none of the three was added only to match, and is
     steering.
   - **The float-copy exception: `CopyF32`.** Where the game's bytes copy a float through a
     core register (`ldr`/`str`, the `core-copy` pattern of `tools/float_copies.py`), write that
     copy as `CopyF32(&dst, &src)` (`include/functions.h`); a Vec3f copied that way is three
     `CopyF32`, one per float, or one `CopyVec3f` (`include/copy_vec3f.h`) where the game's bytes
     match only when the whole vector goes through one inline function. Everywhere else a float is
     copied by plain assignment. The game copies floats both ways: 1,029 functions copy one through
     core registers, 115 only through VFP, and 52 do both. No armcc 5.04 build reproduces the core-register copy from plain C
     (b82, which matches everything else, and b27 copy through VFP; RVCT 4.1 copies through core
     registers but changes most other code), and a helper used throughout a file breaks placed
     functions that copy through VFP ([`docs/compiler.md`](./docs/compiler.md#pure-float-copies)).
     So placement follows the game's bytes, site by site: never apply `CopyF32` file-wide or where
     the game copies through VFP.
     It covers only the core-copy pattern; `struct-vfp` and `int-vfp` stay compiler gaps. Each
     file that uses `CopyF32` says so in its header comment.
   - **`NON_MATCHING` C is context, and follows this rule too.** The build compiles every file
     with `NON_MATCHING` defined and places only the functions that match. A function under
     `#ifdef NON_MATCHING` is compiled with its file, so the statics it uses stay in the file's
     data at the game's offsets and its calls keep a helper out of line, but it is never placed:
     its bytes stay the original's ([`docs/build_pipeline.md`](./docs/build_pipeline.md#non_matching-context)).
     Because it shapes the matching build, its body is held to this section like any other C:
     natural C, mm's form or Grezzo's edits, no steering.
   - **What a match depends on is listed.** `python3 compile.py --context-deps` (the `context`
     check) compiles each file with and without its `NON_MATCHING` C and lists every placed
     function whose bytes differ without it: its statics move (data), or it is compiled or
     inlined differently (code).
   - **Only placed C functions count toward code progress.** A `NON_MATCHING` function, the
     original bytes around the C and the C's data never do; `tools/checks/code_progress.py`
     checks that the report's matched code is exactly the placed functions' code. Data bytes
     from C are checked against the game but are not part of the progress figure.
   - A function written from scratch (no zeldaret counterpart) follows the same rule: plain
     C that a programmer would have written, no codegen tricks.
7. **No bulk generation.** Every function is written or ported on its own, from its own code.
   Writing one body per byte shape and applying it across many addresses, by script or by hand,
   is not accepted, unless it is explicitly allowed for a named set of functions. Functions
   that share a pattern may be written from it, and a script may fill the pattern in, when each
   one is a distinct function whose details (types, offsets, constants, calls) come from its own
   disassembly and each is scored separately. The
   placeholder matches already in `src/game/unsorted/` were written that way; when a function's
   real source file or class is ported, it moves there with named fields
   ([Step 2](#step-2-write-it)).

---

## 7. Submitting work

Work in a branch on your fork, then open a pull request against `main`. Reviewers go through
[`REVIEWING.md`](./REVIEWING.md); checking your PR against it first saves a round trip.

`main` is protected: a contributor's change reaches it through a pull request (the maintainer pushes directly, after
the pre-push hook's checks). A pull request merges once

- CI's two jobs, `checks` and `c-objects`, pass;
- the maintainer has approved it (a push after the approval needs a new one);
- every review thread is resolved.

Force-pushing to `main` and deleting it are blocked. Only the maintainer can bypass these rules.

- **One focused change per PR:** a few matched functions, a structure, a file format, or one
  tool. Smaller PRs are reviewed and merged sooner.
- **Open an issue first** for new tools or workflow changes.
- Names and doc fixes need no issue.

### AI-assisted work

AI tools are allowed. The person who submits the work answers for it, however it was made:

- **Review it yourself first.** Read, check and understand anything AI helped make before you
  hand it to someone else: code, docs, issues, pull request descriptions, review comments.
  Reviewers should not be the first to read it.
- **Be thoughtful and open about AI-written communication.** Say so when AI wrote a message or a
  substantial part of it. Keep it short and accurate, and be ready to answer questions about it
  yourself.
- **Commits belong to people.** No commit is attributed to an AI agent. Its author is the human
  responsible for it, and its message has no AI co-author lines.

### Checks

Every check is in one command, `tools/check.py`. Run it in the build image, where the pinned
formatters are:

```bash
tools/docker-build.sh python3 tools/check.py              # everything
tools/docker-build.sh python3 tools/check.py --fix --quick  # format C and Python, fix lint
```

| Check | What it does |
|---|---|
| `format-c`, `format-py`, `lint-py`, `lint-sh` | clang-format, ruff and shellcheck ([`docs/STYLE.md`](./docs/STYLE.md#formatting)) |
| `types` | each type, macro and helper is defined once, each function and global is declared in one file, and no new field is reached by a byte offset ([`docs/STYLE.md`](./docs/STYLE.md#headers-include)); the cases there already are, in `config/duplicate_types.csv`, may only get fewer |
| `tests` | the pytest suite |
| `game-data` | the leak guard: no game data, compiler, build output or binary file in your changes |
| `report` | the report's headline agrees with its detail; the function table covers `.text` |
| `site` | the project site's data and badges; a push that changes the site also runs its own checks (`site/Dockerfile`) |
| `objects` | `src/` compiles and every function names a real entry, also with `-DNON_MATCHING` |
| `build` | the full build and its md5 (needs your `code.bin`) |
| `matched` | every function matched at the last commit (`config/us/matched.csv`) is still placed by the build; any that is lost is named, with its file (needs your `code.bin`) |
| `game-bytes` | no file in the project, added or not, holds bytes of your `code.bin` |
| `locations` | the source-location symbols, the code layout, the runtime-library page and the progress categories are current (needs your `code.bin`) |
| `report-fresh` | the committed progress report and call graph (`config/us/call_graph.csv`) are what `tools/progress.sh` makes |

**The git hooks** (`sh tools/install_hooks.sh`) run the formatting and lint checks before each
commit and every check before each push. Before each commit the hook also compares the latest
build with `config/us/matched.csv` as committed: a function matched at HEAD and no longer placed
stops the commit, and is named. Otherwise the hook rewrites the list from the build and stages it.
Run `tools/progress.sh` before committing, so the build is current. To remove a matched function
on purpose, commit with `MATCHED_ALLOW_LOST=<address>` and say why. A push
stops if a check fails or if you have uncommitted changes (the checks would not be checking what
you push). They need Docker running.
`git push --no-verify` skips them, but CI runs the same checks, less the ones that need the game,
on every pull request, and a pull request cannot merge until they pass.

**What CI does not check.** `build`, `game-bytes`, `locations` and `report-fresh` need your
`code.bin`, which CI never has, so they run only locally and in the pre-push hook. In particular
the staleness checks of `docs/runtime_library.md` (`tools/runtime_library.py --check`) and
`config/us/progress_categories.csv` (`tools/progress_categories.py --check`) are skipped in CI:
regenerate them yourself after changing the function table, the symbols or
`config/us/runtime_library.csv`.

---

## 8. Quick reference

| Task | Command |
|---|---|
| Extract the executable | `python3 tools/extract_code.py <dump>.3ds orig/us` |
| Fetch the compiler | `sh tools/setup_toolchain.sh` |
| Build and check the md5 | `python3 compile.py` |
| Set up objdiff | `python3 compile.py --setup` |
| Regenerate the progress report | `tools/progress.sh` |
| Look up a name | `grep -i <name> symbols/functions.csv` |
| Convert a 1.0 address to 1.1 | `python3 tools/version_map.py <address>` |
| Shell in the build image | `tools/docker-build.sh` |
| Run every check | `tools/docker-build.sh python3 tools/check.py` |
| Format everything | `tools/docker-build.sh python3 tools/check.py --fix --quick` |
| Find near matches for some C | `tools/docker-build.sh python3 tools/near_match.py <file.c>` |
| Why open functions are still open, and shared near-miss causes | `python3 tools/attempt_causes.py [--groups]` |
| The untried functions called from 10 or more places, most-called first | `python3 tools/most_called.py [--stats]` |
| Regenerate the source-location files and code layout | `python3 tools/source_locations.py && python3 tools/code_layout.py` |
| Regenerate the runtime-library page and the progress categories | `python3 tools/runtime_library.py && python3 tools/progress_categories.py` |

Start with one small function end to end; it covers the whole loop.
