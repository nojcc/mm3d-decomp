# The function table

`config/us/functions.csv` cuts USA 1.1's `.text` (`0x100000`-`0x61D000`) into pieces: one row per
function, with its entry, its size up to the next entry (so the pieces cover `.text` exactly),
its code size (without the literal pool at its end, which is how armcc sizes a function symbol
and what progress counts), whether it is Thumb, and its kind (`func`, `pad` or `data`). The build
places C by it, objdiff's targets are cut by it, and the progress denominator is the sum of the
`func` code sizes. It holds addresses and sizes only.

## How it is made

1. `tools/ghidra/analyze.sh v11` imports your `code.bin` into Ghidra 12.2, runs auto-analysis,
   then `DiscoverFunctions.java` (functions at the targets of calls and pointers Ghidra did not
   follow) and `ExportFunctions.java`, which writes `build/decomp/v11_functions.csv`.
2. `python3 tools/gen_functions.py` turns that list into the table. Ghidra's entries are mostly
   right; these steps fix the kinds of mistake it makes, each counted when it runs:

| Step | What it fixes | Pieces |
|---|---|---|
| pool entries | an entry on another function's literal pool word: moved past the pool, or merged into the piece before | 3 moved, 21 merged |
| merged functions | two functions in one piece: a `push {.., lr}` after a return, a tail branch, the pool, padding, or a `pop {.., lr}` and NOP | 47 split (15 of them in the 54 pieces of 4 KB or more) |
| called NOPs | a NOP that is called starts the function after it, unless that function has a name: the NOP is then a function of its own, `b <the next function>` before armlink's `--branchnop` | 1 merged |
| misread entries | a piece that starts on a conditional branch (flags are undefined on entry, AAPCS) is the middle of the function before; a Thumb `push` read as ARM | 8 merged, 1 marked Thumb |
| jump tables | an entry inside a switch's table of case addresses (`ldr pc, [pc, rN, lsl #2]`), or on one of its cases, is the middle of the switch's function | 10 merged |
| switches | an entry between a switch's jump and its last case, when the jump is in the piece before, is a block that the cases share, as 0x60D740 is in 0x60D484 | 7 merged |
| fall-through pieces | a piece that runs into the next (no branch, return or other write of `pc` at its end) is part of it: Ghidra started the function at its `push` when armcc scheduled loads before it, or cut it at a 64 KB boundary | 623 merged |
| functions after a return | an instruction after an unconditional return or branch that nothing reaches (no branch anywhere, no table, no load) starts a function Ghidra missed: one reached only through a pointer | 230 split off |
| Thumb library | the Thumb runtime library ([`runtime_library.md`](./runtime_library.md)): an entry on each veneer's target (`add ip, pc, #n; bx ip`, and the long `ldr pc, [pc, #-4]` kind, each its own ARM piece), on each Thumb `BL`/`BLX`, ARM `BLX` or address-take (`adr`+1, `ldr`+`add rD, pc`) target and each `push {.., lr}` after a return that starts like a function, on each pointer with the Thumb bit that follows a return or starts with a `push`, and on a `push {.., lr}` behind an ARM function's literal pool that a Thumb `BL` calls; a Thumb entry nothing reaches, in the middle of a routine, merged back | 123 added, 4 merged |
| kinds | a lone NOP that a pointer reaches (a vtable slot, an actor's table) is a function: its one instruction was `b <the next function>`, which armlink's `--branchnop` made a NOP. Other NOP or zero pieces nobody branches to are `pad`; a piece that is never code is `data` | 38 such functions, 0 pad, 2 data |

The fall-through rule keeps an entry apart when a `BL` calls it, when it is named, when a NOP
pads it (functions are aligned; armcc chains a tail into the next function after a
`pop {.., lr}` this way), when the piece before ends in data (a word with a condition other than
"always": a string's tail, a jump table), and when the piece before is a C++ `this`-adjusting
thunk (`add`/`sub r0, r0, #imm`), which armcc places in front of its target. The split after a
return is not tried in a piece with a computed jump (`add pc, pc, rN, lsl #k`): a switch whose
cases are reached by arithmetic on `pc` has blocks after returns that no branch names.

A named function whose first instruction is that `add`/`sub` (armcc schedules a member's address before
the `push`) is one piece with the code after it, not a thunk: 0x196C44, 0x196C58, 0x1B8998, 0x1634E4,
0x5F8D7C and 0x5FB598. A `b` right after a `pop {.., lr}` belongs to the piece with the `pop`
(0x2AE15C).

A name in `symbols/functions.csv` gives its address an entry. Eleven don't yet (`HELD_NAMES` in the script):
they were named after the table was last generated, and each is a function of its own inside another's row, as
`EnTorch2_UpdateIdle` is in 0x4E3E44. Giving them rows adds 15 pieces and changes the counts, so it is a change to
make on its own.

`python3 tools/gen_functions.py --check` compares the committed table with what the script writes
(`tools/check.py` runs it where the Ghidra list is present).

## Code size

`code` is the size armcc gives the function's symbol, which is what objdiff compares and what
progress counts. Alignment padding after the function (zero or NOP words nothing loads) is never
in it. The literal pool at its end is left out when only integer loads (`LDR`) read it, and kept
when a `VLDR` reads a word of it (a float or double constant), or when it
holds a string an `ADR` points at (0x5F32B8's "main"). That rule predicts the symbol size
of all 289 functions compiled so far: OoT3D's matched C, the N64 game's `z_lib.c` and `src/`.

## Today

17616 pieces: 17348 ARM and 266 Thumb functions (5,311,934 bytes of code), no padding pieces
and 2 data pieces (`0x10009C`, `0x5F87E0`).

## Rows and the report's function count

The progress report counts functions, not rows: objdiff's targets hold only the `func` pieces,
so its `total_functions` is the table's rows less the padding and data pieces. Nothing else is
dropped; `text_coverage.py` checks that every `func` piece is in the report exactly once and
prints the sum:

```bash
python3 tools/checks/text_coverage.py
# text_coverage: 17616 rows in config/us/functions.csv = 17614 func (the report's 17614 functions) + 0 pad + 2 data
```

The file has one more line than it has rows: its header.

## Checks

- `tools/checks/text_coverage.py` (CI): the pieces cover `.text` with no gap or overlap, and
  the progress report counts each `func` piece once, at its code size.
- The Thumb library step, checked against three independent readings of the disassembly: it
  finds the routines they named behind veneers, callbacks and calls, and the three entries
  they found starting inside another routine (`0x101000`, `0x101010`, `0x101640`), plus
  `0x100400` (the last `bx lr` of the routine before). Four routines they named are left inside
  their pieces because nothing in the bytes reaches them (`0x100272`, `0x10028C`, `0x1013C8`,
  `0x2FF220`).
- Spot checks of random boundaries in the disassembly: 20 of 20 before the fall-through step
  (seed 20261205). Fall-through merges: 28 read by hand, 27 right; the rule was narrowed for the
  one that was not (a chained tail behind a NOP). Splits after a return: the first version split
  switch cases (reached through address tables and computed jumps); after the jump-table and
  computed-jump exclusions, 12 of 12 read by hand are functions.
- A matched C function must fit its piece; `compile.py` stops when one does not, which is how
  the split inside `IChain_Apply_Vec3s` (`0x32FFF0`, cut at `0x330000`) was found. objdiff
  scoring a byte-identical function below 100% is how the code-size rule and the function Ghidra
  missed after `FUN_001ee1dc` (candidate `Math_Vec3f_Sum`) (`0x1EE210`) were found.
