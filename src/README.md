# `src/`: the decompiled C

Every file here compiles with armcc 5.04 b82 (`docs/compiler.md`), or RVCT 4.1 b1049 for Nintendo's SDK in `sdk/`
and the sound library in `sound/` (`docs/sdk.md`), and every function
in it compiles to exactly the bytes of the function it replaces in USA 1.1's
`code.bin`. `compile.py` puts each one back at its address and checks the md5 of the
result.

## Layout

One file per original source file, named as the game's own assert strings name it
(`z_actor.cpp`, `z_play.cpp`, ...) and placed as OoT3D places it (`src/game/`). Where
the game never names the file, use the N64 game's or OoT3D's name for the same code
(`z_lib.cpp`, `z_collision_check.cpp`). Where neither does, use a placeholder named after
the code (`anim_player.cpp`) and say so in the file's header comment.

Small functions whose source file is unknown, and that share their shape with many others (an
empty function, a constant return, one load or store, a tail call), go in `src/game/unsorted/`,
one file per shape (`empty_and_const.cpp`, `field_stores.cpp`), all named `FUN_<address>`. A file
there may instead be named after what its functions evidently do, when the code shows it: the
singleton, class or layout they all call (`sfx_mgr_wrappers.cpp`, `seq_player_mgr_wrappers.cpp`,
`ui_common_layouts_users.cpp`). Its header comment gives that evidence. Either way, the name says
nothing about the game's own source file: when a function's real file is ported, move the function
into it.

The sound library's player and command code goes in `src/sound/`, with its headers in `include/sound/`. A file goes there
only when the function's callers, data or neighbours show that it is the library's.

An actor's file and its own header go in `src/game/actors/<Name>/`, as OoT3D places them
(`src/game/actors/En_Maruta/z_en_maruta.cpp` and `.h`). The header holds the actor's struct,
as far as the functions in the file read it. N64 C's `this` is `self` in C++, as in OoT3D.
A soft sprite effect's goes in `src/game/effects/<Name>/` the same way. An unused `pad` variable,
which the N64 decompilation keeps for stack layout, is left out.

## Rules

- Wrap free functions in `extern "C" { }`: the build finds their address by their
  unmangled name.
- Write a C++ member function as one, outside `extern "C"`, with its class declared once
  in the owning header (`AnimPlayerList::Update` in `anim_player.cpp`, the class in
  `include/z3Dactor.h`). Its row in `symbols/functions.csv` gives the project's name and,
  in the `mangled` column, the symbol armcc gives it (`_ZN14AnimPlayerList6UpdateEv`); the
  build places it by that. `arm-none-eabi-nm` on the object prints the symbol.
- A function's name comes from `symbols/functions.csv`. An unnamed one is
  `FUN_<address>` (8 lowercase hex digits), and the build places it there.
- Everything the C refers to must have an address: functions in
  `symbols/functions.csv`, globals in `symbols/data.csv`, or `FUN_`/`DAT_<address>`.
- The build places the data a file defines (tables, statics, its own globals) and compares it with
  the game: name each object's address in `symbols/data.csv`, with the file as its `unit`
  ([`docs/build_pipeline.md`](../docs/build_pipeline.md#data-units)). Declare a global no C file
  defines yet `extern`, with its address there too.
- A function must be no larger than the original; the build stops if it is.

## Where the C comes from

Almost all of it is zeldaret's C (CC0): Ocarina of Time 3D's matched files and the N64
Majora's Mask, compiled as is or over MM3D's struct layouts. Each file's header comment says
which repository, commit and file it comes from, and what changed;
[`docs/oot3d_shared.md`](../docs/oot3d_shared.md) lists every function with its evidence.
`anim_player.cpp` is the project's own: the probe in [`docs/compiler.md`](../docs/compiler.md)
("C++") showed it compiles to the game's bytes.
