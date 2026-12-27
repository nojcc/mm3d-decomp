/* armcc 5.04 b82. FUN_005fc070 is NON_MATCHING: see the comment on it. */
/* FUN_005fc070: the Bombers' Notebook schedule data's item for a {row, col, slot} key: the u8 group index in the 5x8
 * table at +0x178 (0xFF for none) picks one of the eight 0x24-byte groups at +0x1A0, whose slot byte at +0x1E picks
 * an 0x18-byte item at +0x2C0. Called from ScheduleScreen_FillTable (on ScheduleScreen +0x3D8) and 0x5B312C.
 * Written from the game's code; no assert string names the file. */
#include "global.h"

struct Unk5FC070Key {
    /* 0x0 */ u8 row;
    /* 0x1 */ u8 col;
    /* 0x2 */ u8 slot;
};

struct Unk5FC070Group {
    /* 0x00 */ char unk_00[0x1E];
    /* 0x1E */ u8 items[6];
    /* 0x24 */
};

struct Unk5FC070Item {
    /* 0x00 */ char unk_00[0x18];
};

struct Unk5FC070 {
    /* 0x000 */ char unk_000[0x178];
    /* 0x178 */ u8 groupIndex[5][8];
    /* 0x1A0 */ Unk5FC070Group groups[8];
    /* 0x2C0 */ Unk5FC070Item items[1];
};

#ifdef NON_MATCHING
// About 14 words off. It matches with the group looked up in a helper that nothing shows the game has, which is
// steering (CONTRIBUTING section 6).
extern "C" Unk5FC070Item* FUN_005fc070(Unk5FC070* self, Unk5FC070Key* key) {
    Unk5FC070Group* group = NULL;
    u8 index = self->groupIndex[key->row][key->col];

    if (index != 0xFF) {
        group = &self->groups[index];
    }
    return &self->items[group->items[key->slot]];
}
#endif
