# Versions: USA 1.0 and 1.1

The project targets unpatched USA **1.1** (Rev 1). USA 1.0 matters only because
the project's earlier notes, Project Restoration and most mods use its layout.
Both are CTR-P-AJRE, title ID 0004000000125500; the hashes are in
[`config/versions.json`](../config/versions.json).

| | 1.0 | 1.1 |
|---|---|---|
| exheader remaster version | 0 | 2 |
| `code.bin` md5 | `642437817cee4a6ee73c4518fd1fe71f` | `44ff75629b2902c5135b9040e115e979` |
| `.text` | `0x100000`-`0x61D000` | same |
| `.rodata` | `0x61D000`-`0x64B000` | same |
| `.data` | `0x64B000`-`0x6B1000` | same |
| `.bss` | `0x6B1000`-`0x7CE938` | `0x6B1000`-`0x7CE934` |
| build path in assert strings | `C:\Jenkins\workspace\joker\` | `C:\Jenkins\workspace\joker-1_1_0\` |

The segments did not move. Inside `.text`, code shifts by up to a few hundred
bytes where 1.1 changed something and returns to the same offset in many places.
`.bss` is almost unchanged: of the 732 `.bss` pairs the literal pools give, 687 are
at the same address and the rest move by 4 or 8.

## The address map

`tools/version_map.py` pairs the versions from the two `code.bin` files and the
function lists `tools/ghidra/analyze.sh` exports. It writes
`symbols/version_map.csv` (function and data pairs) and, for review,
`build/decomp/version_map_report.txt`.

- **Functions.** Pairs are first made where a function's instructions are identical
  once branch targets and image addresses are masked (14189). Between those, the
  remaining functions are paired in order where both sides have the same count
  (2649). 181 functions of 1.0 and 165 of 1.1 stay unpaired; a third are 16 bytes or
  less.
- **Data.** A literal-pool word that points outside `.text` in a paired function gives
  a data pair (4837, decided by majority vote).
- **Any other address.** `.text` is cut at each paired function and each piece is
  aligned instruction by instruction with its 1.1 counterpart; `.rodata` and `.data`
  are cut at each data pair and aligned byte by byte. 99.5% of `.text` maps this way.
  What is left falls back to the offset of the data pairs on either side.

```bash
python3 tools/version_map.py 0x1F6524 0x64656C
# 0x1F6524 -> 001f6314  (text-aligned)
# 0x64656C -> 00646c74  (data-aligned)
```

`tools/convert_to_v11.py` used the map to rewrite every address in the repository.
It refuses to write a function it cannot map, and an address it cannot place is
kept and marked "(1.0)" (none were). `docs/code_layout.md` and
`docs/source_file_attribution.md` were 1.0 analysis output; both were later
regenerated from 1.1 by `tools/code_layout.py` and `tools/source_locations.py`.

## What 1.1 changed

205 order-paired functions differ: 120 changed size and 85 kept their size but
changed instructions. The source files whose assert lines moved, which narrows
where the changes are:

| File | 1.0 assert lines | 1.1 assert lines |
|---|---|---|
| `MessageManager.cpp` | 177, 983 | 181, 987 |
| `fileEntityContainer.cpp` | 82 | 85 |
| `graph.cpp` | 1931, 2205, 2525 | 1932, 2219, 2543 |
| `z_en_mag.cpp` | none | 1178 (new) |
| `z_player.cpp` | 28254 | 28263 |

Named functions that changed:

| Function | 1.0 | 1.1 | Size |
|---|---|---|---|
| `Game_Loop` | `0x104470` | `0x104444` | 3908, instructions changed |
| `MessageWindow_SetText` | `0x1D11CC` | `0x1D0FC4` | 844, instructions changed |
| `BgCheck_Allocate` | `0x29B738` | `0x29B5D4` | 1376 -> 1400 |

The full list is in the report's "order-paired functions that differ" section.
