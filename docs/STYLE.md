# Style & naming conventions

MM3D is a C++ game built by Grezzo on the N64 *Majora's Mask* engine. The
project uses the N64 decompilation's names where a function or field is shown to
be the same one, the developers' own names where the binary attests them (assert
paths, layout and widget names in RomFS), and plain placeholders everywhere
else. Placeholders are always preferred over guessed names.

## Files & modules

- **One module = one original source file.** A module is named after the `.cpp`
  file an assert string names, without the extension: `z_player.cpp` becomes
  `src/z_player/`. See [`src/README.md`](../src/README.md) for the placement
  tiers (`anchored`, `helper1`).
- Decompiled functions are files named `<module>_<vaddr8>[_<name>].c`. The name
  suffix appears only once a doc pins the function's role.
- Findings go in the subsystem's doc under `docs/` (`player_draw.md`,
  `camera.md`, `ui.md`, ...). File formats go in `docs/formats/`.

## Names

| Kind | Convention | Example |
|------|------------|---------|
| Function | `Subsystem_Verb[Noun]`, matching the N64 name where the function is the same | `Play_Update`, `UiLayout_FindWidget` |
| Unnamed function | Ghidra's default | `FUN_00204430` |
| Global data | `g`-prefixed | `gCommonData`, `gNngxState` |
| Unnamed global | Ghidra's default | `DAT_001f60b0` |
| Struct / typedef | PascalCase, `typedef struct X { ... } X;` | `SaveData`, `RespawnData` |
| Struct field | camelCase; unknown fields `unk_<offset>` | `buttonItems`, `unk_68` |
| Constant | `UPPER_SNAKE`, grouped by prefix | `ITEM_MASK_DEKU`, `EQUIP_BUTTON_X` |

## `include/z3D.h`

- Every struct field carries its offset: `/* 0x14 */ uint8_t buttonSlots[4][5];`
- Use the fixed-width types from `<stdint.h>`.
- A trailing comment says what the field holds, or where it is documented, in a
  few words.
- A global declared `extern` carries its address: `extern NngxState gNngxState; // 0x007B2700`

## `symbols/functions.csv`

- Two columns, `vaddr,name`. The address is 8 lowercase hex digits with no `0x`.
- Sorted by address. One row per function.
- Addresses are for unpatched USA 1.1. Convert a 1.0 address with
  `python3 tools/version_map.py <address>`.

## Hard rules

- **Evidence first.** A name lands with the doc that justifies it, in the same
  commit. Never invent a name the evidence does not support.
- **A better-evidenced name supersedes an older one.** Otherwise leave the
  existing name.
- **No game data** in the repository, in any form.
