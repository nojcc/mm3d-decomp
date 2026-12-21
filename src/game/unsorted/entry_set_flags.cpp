/* armcc 5.04 b82 matched TU. */
/* FUN_005e1a20: fills entry `index` of the five 8-byte entries at +0x148 (two u8, an s16, an f32) and sets a flag
 * byte for it: +0x143 for entry 0, +0x144 for entry 1, +0x147 for entries 2 to 4; called from 0x3C5F64 and 0x59D220.
 * Written from the game's code; no assert string names the file. */
#include "global.h"

struct Unk5E1A20Entry {
    /* 0x0 */ u8 unk_0;
    /* 0x1 */ u8 unk_1;
    /* 0x2 */ s16 unk_2;
    /* 0x4 */ f32 unk_4;
};

struct Unk5E1A20 {
    /* 0x000 */ char unk_000[0x143];
    /* 0x143 */ u8 unk_143;
    /* 0x144 */ u8 unk_144;
    /* 0x145 */ char unk_145[0x2];
    /* 0x147 */ u8 unk_147;
    /* 0x148 */ Unk5E1A20Entry entries[5];
};

extern "C" void FUN_005e1a20(Unk5E1A20* self, s32 index, u8 arg2, u8 arg3, s16 arg4, f32 arg5) {
    self->entries[index].unk_0 = arg2;
    self->entries[index].unk_1 = arg3;
    self->entries[index].unk_2 = arg4;
    self->entries[index].unk_4 = arg5;

    switch (index) {
        case 0:
            self->unk_143 = 1;
            break;
        case 1:
            self->unk_144 = 1;
            break;
        case 2:
        case 3:
        case 4:
            self->unk_147 = 1;
            break;
    }
}
