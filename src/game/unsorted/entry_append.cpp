/* armcc 5.04 b82 matched TU. */
/* FUN_00156b38: appends a 0x10-byte entry (arg1, arg4, arg2, arg3) at +0x14 and bumps both counts (callers
 * 0x1413E0 and 0x5EB5E0). Written from the game's code; no assert string names the file. */
#include "global.h"

struct Unk156B38Entry {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ u32 unk_08;
    /* 0x0C */ u32 unk_0C;
}; // size = 0x10

struct Unk156B38 {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ s32 total;
    /* 0x0C */ s32 count;
    /* 0x10 */ char unk_10[0x4];
    /* 0x14 */ Unk156B38Entry entries[1];
};

extern "C" void FUN_00156b38(Unk156B38* self, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    self->entries[self->count].unk_00 = arg1;
    self->entries[self->count].unk_04 = arg4;
    self->entries[self->count].unk_08 = arg2;
    self->entries[self->count].unk_0C = arg3;
    self->count++;
    self->total++;
}
