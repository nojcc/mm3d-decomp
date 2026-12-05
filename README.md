# mm3d-decomp

Reverse engineering and decompilation of *The Legend of Zelda: Majora's Mask 3D*
(Nintendo 3DS, 2015, Grezzo / Nintendo). The goal is to recover the game's
structures, functions and behavior from the retail executable, one source file
at a time, with every name and layout backed by evidence from the binary or
from the running game.

| key | product code | region | version | executable | status |
|-----|--------------|--------|---------|------------|--------|
| `us` | CTR-P-AJRE | USA | 1.0 layout | `.code` (ExeFS) | reverse engineering (primary) |

MM3D has no public decompilation and ships with no symbols. Everything in this
repository comes from the retail code image and from watching the game run.

## Goal

Recover MM3D's code as readable C/C++ and document its data, organized by the
original source files the developers' own assert strings name (`z_player.cpp`,
`z_play.cpp`, `MenuMapState.cpp`, and about 100 more). The project only studies
the game. There is no port and no game data in this repository.

### Scope

| Piece | On the cartridge | In scope | State today |
|---|---|---|---|
| Main executable | ExeFS `.code`, about 5.9 MB loaded at `0x00100000` | yes | 12054 functions inventoried, 174 named in `symbols/functions.csv` |
| Structures and globals | inside `.code` | yes | `include/z3D.h` |
| Asset formats | RomFS (`.gar`, `.gar.lzs`, `.zsi`, `.cmb`, `.csab`, `.gzf`) | yes, as formats | `docs/formats/` |
| System modules and SDK | firmware, `nn::` libraries | no | not studied |

### Build

The USA **1.0** executable (asset paths `C:\Jenkins\workspace\joker\...`).
Project Restoration v110 produces this layout from the USA 1.1 dump, so mods
built on Project Restoration use these addresses unchanged. For example, the LDR
at `0x1F6524` and the `z_player.cpp(28254)` string at `0x64656C` are byte-exact
in its output. Disassemble that layout, not the 1.1 dump itself: code between
those points moves by tens to hundreds of bytes.

## How it works

- **Static RE.** `tools/extract_code.py` pulls `.code` out of a decrypted dump
  and decompresses it. Ghidra (headless) analyzes it, and the scripts in
  `tools/` dump functions, decompile them by address and map them to source
  files.
- **Source-file attribution.** A function is placed in a module only when its
  own body loads the address of an assert string naming that `.cpp` file, or
  when it is called only from such a function. See
  [`docs/source_file_attribution.md`](./docs/source_file_attribution.md) and
  [`docs/code_layout.md`](./docs/code_layout.md).
- **Live RE.** Names and field layouts are checked against the running game in
  a modded Azahar emulator by reading and writing RAM, injecting input and
  taking screenshots. A name stays out of the repository until the game's
  behavior confirms it.

```
┌──────────────────────────────────────────────────────────────┐
│  Ghidra headless + tools/*.py + Azahar (live RAM / input)    │
│  ground truth: the USA 1.0 .code image, base 0x00100000      │
└──────────────────────────────────────────────────────────────┘
```

Related work this project draws on (licences and how each is used are in
[`docs/prior-art.md`](./docs/prior-art.md)):
- [zeldaret/mm](https://github.com/zeldaret/mm), the N64 decompilation of the
  engine's ancestor
- [Project Restoration](https://github.com/leoetlino/project-restoration), for
  the 1.0 layout and struct names

## Layout

```
.
├── include/z3D.h            structures, globals and constants of the 1.0 layout
├── symbols/functions.csv    named functions: vaddr,name
├── src/                     decompiled output, one directory per original .cpp
│                            (regenerated locally, gitignored; see src/README.md)
├── docs/                    per-subsystem findings (player, camera, UI, save, ...)
│   └── formats/             RomFS file formats (LzS, GZF, scene files)
├── tools/                   extraction, Ghidra scripts, attribution
├── build/                   Ghidra projects and raw decompiler output (gitignored)
└── scratch/                 your decompressed .code and local work (gitignored)
```

## Setup

You need your own legally dumped and decrypted copy of the game. This repository
ships no game data. Never commit any.

```bash
# 1. Extract and decompress the executable from your decrypted dump.
#    Set ZELDA3D_TOOLS to the directory holding ctr_romfs.py (the NCCH parser).
python3 tools/extract_code.py "<your dump>.3ds" scratch/mm3d.code

# 2. Import it into a Ghidra project: ARM little-endian, 32-bit, base 0x00100000.
analyzeHeadless build/ghidra-mm3d mm3d -import scratch/mm3d.code \
  -processor ARM:LE:32:v6 -loader BinaryLoader -loader-baseAddr 0x00100000

# 3. Decompile any function by address into build/decomp/.
MM3D_DECOMP_OUT=$PWD/build/decomp DECOMP_TARGETS=0x001f5e88 \
  analyzeHeadless build/ghidra-mm3d mm3d -process -noanalysis \
    -scriptPath tools -postScript DumpDecomp.py
```

Step 1 should produce a code image whose first bytes disassemble as ARM at
`0x00100000`:

```bash
objdump -b binary -m arm --adjust-vma=0x00100000 -D scratch/mm3d.code | head
```

## Measuring progress

Two figures track progress, and both are regenerated from the image rather than
typed by hand:

- **Attributed functions.** Functions tied to their original source file on the
  binary's own evidence. `tools/run_source_attribution.py` regenerates the
  count. See [`docs/source_file_attribution.md`](./docs/source_file_attribution.md).
- **Named functions.** Rows in `symbols/functions.csv`, each confirmed in the
  disassembly or in the running game.

This is not yet a matching decompilation. There is no build that compiles the C
back into the retail `.code`, so no matched-code percentage is reported.

## Contributing

Contributions are welcome. [`CONTRIBUTING.md`](./CONTRIBUTING.md) covers setup,
the workflow for identifying and documenting a function, and the rules for
names. [`docs/STYLE.md`](./docs/STYLE.md) covers naming and file conventions.
Open an issue to coordinate on something larger or to ask a question.

## Legal

This repository contains no copyrighted Nintendo or Grezzo assets: no ROM, no
executable, no RomFS files. You must supply your own legally obtained dump. The
documentation records addresses, structure layouts and file formats observed in
the retail game for interoperability and research.

Trademarks of *The Legend of Zelda*, *Majora's Mask*, *Nintendo* and *Grezzo*
belong to their respective holders. This project is for preservation,
education and non-commercial research.

## License

The original code, tooling and documentation in this repository are released
under the [MIT License](./LICENSE). This covers only the project's own authored
work: the tools, the headers, the documentation and the reconstructed code.

It grants no rights to *Majora's Mask 3D* itself. The game, its code and its
assets remain the property of Nintendo. This is an independent, unofficial
reverse-engineering project, and it is not affiliated with, authorized by, or
endorsed by Nintendo or Grezzo.

By contributing, you agree that your contributions are licensed under the same
MIT License.
