# Style & naming conventions

MM3D is a C++ game Grezzo built on the N64 *Majora's Mask* engine, and it shares that engine
with *Ocarina of Time 3D*. This project uses the names and code style of the zeldaret projects
for those games ([zeldaret/mm](https://github.com/zeldaret/mm),
[zeldaret/oot3d](https://github.com/zeldaret/oot3d)), so code and names move freely between
them. Placeholders are always preferred over guessed names.

## Where a name comes from

Strongest evidence first:

1. **A byte match with zeldaret's C.** If a function in zeldaret/oot3d or zeldaret/mm compiles to
   this function's bytes (as is, or over MM3D's struct layout), it takes that function's name.
   [`docs/oot3d_shared.md`](./oot3d_shared.md) lists every one so far.
2. **The game's own strings.** Assert strings name the original source files
   (`z_player.cpp(28254)`), and RomFS names layouts and widgets.
3. **Structural alignment** with an N64 function, or one zeldaret/oot3d names: the same calls, constants, struct offsets
   and control flow, point for point. One resemblance is not enough.
4. **Otherwise a placeholder:** `FUN_<address>`, `DAT_<address>`, `unk_<offset>`.

A function with no counterpart in the other games is named in the same pattern as its
neighbours only when its code is not ambiguous.
A match proves the code at an address, not which function it is: when two or more zeldaret
functions, or two or more game functions, have the same code shape, the name needs independent
evidence (a placed caller, a placed table or literal pool that holds it, a specific placed callee, itself trusted, that its
counterpart also calls, or a location string), or it stays `FUN_<address>` with the counterpart
in symbols/functions.csv's `candidate` column. `tools/checks/name_evidence.py` enforces this. A
better-evidenced name supersedes an older one; otherwise leave the existing name.

## Names

| Kind | Convention | Example |
|---|---|---|
| Function | zeldaret's name; new ones `Subsystem_Verb[Noun]` | `Actor_Kill`, `Math3D_PlaneF` |
| Actor function | `<Actor>_<Verb>`, as zeldaret/mm | `EnTest_Update` |
| Unnamed function | `FUN_` + 8 lowercase hex digits | `FUN_00204430` |
| Global data | `g` prefix; file-local `s` prefix | `gCommonData`, `sIChainHandlers` |
| Unnamed global | `DAT_` + 8 lowercase hex digits | `DAT_001f60b0` |
| Struct / typedef | PascalCase, `typedef struct X { ... } X;` | `PlayState`, `TriNorm` |
| Struct field | camelCase, zeldaret's name; unknown fields `unk_<offset>` | `yawTowardsPlayer`, `unk_138` |
| Constant | `UPPER_SNAKE`, grouped by prefix | `ITEM_MASK_DEKU` |

## Source files

- **`src/game/<file>.cpp`**, one per original source file, named as the game's assert strings
  name it (`z_actor.cpp`). Where the game never names the file, use the N64 game's or
  OoT3D's name for the same code (`z_lib.cpp`, `sys_math3d.cpp`). Rules for a file are in
  [`src/README.md`](../src/README.md).
- **First line:** `/* armcc 5.04 b82 matched TU. */`, or `/* RVCT 4.1 b1049 matched TU. */` in `src/sdk/` and `src/sound/`
- **Then a credit comment** for any C taken from another project: its repository and license,
  the commit, the file, and what changed. For example:

  ```c
  /* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
   * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/sys_math3d.c.
   * Function bodies unchanged. Math3D_Plane is static here: MM3D inlines it. */
  ```

- **Bodies copied from zeldaret stay as they are** unless the match needs a change, and the
  credit comment names each change. That keeps them diffable against the source.
- **Code style is zeldaret/mm's,** and `.clang-format` (theirs) enforces it: 4-space indent,
  braces on the same line, 120 columns. Write braces on every `if` and one declaration per line
  yourself; the formatter does not add them. `python3 tools/check.py --fix --quick` formats
  everything, and the checks fail on unformatted C (see "Formatting" below).
- Wrap free functions in `extern "C" { }`: the build finds them by their unmangled name. A C++
  member function is written as one, with its class declared once in the owning header, and its
  `symbols/functions.csv` row carries the mangled symbol in the `mangled` column
  ([`src/README.md`](../src/README.md)). Don't call a virtual method by hand through a vtable
  cast to keep a function C.

## Functions that do not match yet (`NON_MATCHING`)

Only matching C is placed in the image. C that is right but not yet byte-identical can still be
committed, so the next person starts from it:

```c
#ifdef NON_MATCHING
// Equivalent, but armcc allocates r4 and r5 the other way round.
void Foo_Bar(Foo* this) {
    ...
}
#endif
```

- The build compiles every file with `NON_MATCHING` defined, and the function is the file's
  context: compiled, so its statics and its calls shape the file as in the original, but never
  placed. Its original bytes stay in place and it does not count as matched
  ([`build_pipeline.md`](./build_pipeline.md#non_matching-context)).
- A file with `NON_MATCHING` C is also compiled without it, into `build/us/obj_plain/`.
  `python3 compile.py --context-deps` lists the placed functions whose bytes depend on the
  context. `python3 compile.py --objects` checks that each function, context or not, names a
  real entry. `tools/check.py` and CI run both.
- It follows CONTRIBUTING §6 like any other C: natural C, no steering.
- The comment above it says what differs. Remove the `#ifdef` in the commit that makes it match.
- Never a function that does not do what the original does: `NON_MATCHING` means "same
  behaviour, different bytes".

## Source-location strings

The game's asserts and allocations pass a string naming the source file and line,
`"<path>\\fileEntityContainer.cpp(85)"`. A C function that passes one uses the symbol for the
original string, never a literal (a literal is a new string, which the build cannot place):

```c
#include "source_locations.h"
    FUN_001df978(..., LOC_fileEntityContainer_cpp_85);
```

`LOC_<file>_<ext>_<line>` is at the string's address in `symbols/source_locations.csv`, declared
in `include/source_locations.h`. Both are generated by `tools/source_locations.py`
([`source_file_attribution.md`](./source_file_attribution.md)); don't edit them.

## Headers (`include/`)

| File | Holds |
|---|---|
| `types.h` | the short types (`s8` ... `f64`, `u32`) from OoT3D's `types.h` |
| `z3D.h` | includes every subsystem header below |
| `z3D<subsystem>.h` | one subsystem's structures, globals and constants, as laid out in USA 1.1, named as zeldaret/mm's `z64<subsystem>.h`: `actor`, `camera`, `cutscene`, `gfx`, `input`, `item`, `layout`, `math`, `message`, `play`, `player`, `save`, `scene`, `schedule`, `ui` |
| `color.h` | colour types, from OoT3D's `color.hpp` |
| `functions.h` | prototypes of the game's functions, grouped by source file |
| `variables.h` | `extern` declarations of globals no subsystem header holds |
| `macros.h` | small macros shared with zeldaret (`SQ`, `ABS`) |
| `global.h` | includes all of the above; a source file includes only this |
| `source_locations.h` | generated: the source-location string symbols (below); include it where used |

- Every struct field carries its offset: `/* 0x14 */ u8 buttonSlots[4][5];`
- Define a type, macro or inline helper once, in the header of the actor or subsystem that owns it, and
  declare a function or global that two files use once, in a header, with one type. Look for an existing
  one before writing another. A type or global with no known owner
  that two files use gets a header of its own (`include/unk_<address>.h`).
- Reach a field by its name, not by a byte offset: `self->unk_1C`, not `*(u32*)((char*)self + 0x1C)`. If the
  class is not known, a small struct with the one field will do.
- `tools/checks/duplicate_types.py` checks these. The cases there already are, are in
  `config/duplicate_types.csv`, which may only shrink: after fixing one, run it with `--write`.
- A field's trailing comment says what it holds, or which doc has the evidence, in a few words.
- A definition taken from zeldaret carries a one-line credit above it:
  `// From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/z64math.h.`
- A global the C uses but no C file defines yet is declared `extern` in its subsystem's header (or
  `variables.h`), and its address goes in `symbols/data.csv`, where the build looks it up.
- Data a file defines (its statics and its own globals) stays in that file, as zeldaret/mm writes
  it, and each object's address goes in `symbols/data.csv` with the file as its `unit`; the build
  places the file's data sections there ([`build_pipeline.md`](./build_pipeline.md#data-units)).
- Each header compiles on its own: it includes the headers it uses (`tests/test_headers.py`
  checks). A new subsystem header is added to `z3D.h`.

## `symbols/`

- `functions.csv`: `vaddr,name,mangled`. `data.csv`: `vaddr,name,unit`, where `unit` is empty for
  a global and the source path without its suffix for an object a C file defines.
  `source_locations.csv` has the same first two columns and is generated.
- `removed.csv`: `name,evidence`, the functions armlink removed from the game, which the build
  compiles but does not place ([`build_pipeline.md`](./build_pipeline.md#functions-the-linker-removed)). The address is 8 lowercase hex
  digits with no `0x`, for unpatched USA 1.1.
- Sorted by address, one row per symbol. The build places a C function by looking its name up
  here, so a name in C and in this file must agree.
- Convert a 1.0 address with `python3 tools/version_map.py <address>`.
- `config/us/functions.csv` (every function's address and size) is generated by
  `tools/gen_functions.py`. Never edit it by hand ([`function_table.md`](./function_table.md)).

## Docs

- Evidence goes in the subsystem's doc under `docs/` (`camera.md`, `player_draw.md`, ...), file
  formats in `docs/formats/`. A function matched from zeldaret's C goes in
  [`oot3d_shared.md`](./oot3d_shared.md) with its address and what the match shows.
- Every address in a doc is USA 1.1 unless its header says otherwise.

## Hard rules

- **Evidence first.** A name lands with the doc that justifies it, in the same commit.
- **No game data** in the repository, in any form.
- **Generated files are regenerated, not edited:** `config/us/functions.csv`, `objdiff.json`,
  `progress/report.json`, and the source-location files above.

## Formatting

| Files | Formatter and linter | Settings |
|---|---|---|
| C and C++ in `src/`, `include/` | clang-format | `.clang-format` (zeldaret/mm's) |
| Python | ruff format, ruff check | `ruff.toml` |
| Shell scripts, git hooks | shellcheck | defaults |

The versions are pinned in `docker/requirements.txt` (formatters change their output between
versions) and installed in the build image. `python3 tools/check.py --fix --quick` applies all of
them; the pre-commit hook and CI fail on anything unformatted.
