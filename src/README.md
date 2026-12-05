# `src/`: the decompiled C

Every file here compiles with armcc 5.04 b82 (`docs/compiler.md`), and every function
in it compiles to exactly the bytes of the function it replaces in USA 1.1's
`code.bin`. `compile.py` puts each one back at its address and checks the md5 of the
result.

## Layout

One file per original source file, named as the game's own assert strings name it
(`z_actor.cpp`, `z_play.cpp`, ...) and placed as OoT3D places it (`src/game/`). Where
the game never names the file, use the N64 game's or OoT3D's name for the same code
(`z_lib.cpp`, `z_collision_check.cpp`).

## Rules

- Wrap the file in `extern "C" { }`: the build finds a function's address by its
  unmangled name.
- A function's name comes from `symbols/functions.csv`. An unnamed one is
  `FUN_<address>` (8 lowercase hex digits), and the build places it there.
- Everything the C refers to must have an address: functions in
  `symbols/functions.csv`, globals in `symbols/data.csv`, or `FUN_`/`DAT_<address>`.
- Data (strings, tables, statics) is not placed yet: declare it `extern` and name its
  address in `symbols/data.csv`.
- A function must be no larger than the original; the build stops if it is.

## Where the C comes from

So far, all of it is zeldaret's C (CC0): Ocarina of Time 3D's matched files and the N64
Majora's Mask, compiled as is or over MM3D's struct layouts. Each file's header comment says
which repository, commit and file it comes from, and what changed;
[`docs/oot3d_shared.md`](../docs/oot3d_shared.md) lists every function with its evidence.
