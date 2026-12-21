/* armcc 5.04 b82 matched TU. */
/* FUN_0012593c (0x12593C): resets a small state block: words +0x0, +0x4, +0x8, +0xC and +0x14 to 0 and the byte at
 * +0x18 to 1, stored in the game's order (callers 0x1092CC, 0x166FB4 and FUN_005e1b04). Written from the game's code:
 * no zeldaret counterpart. No assert string names the file, so the name is a placeholder. */
#include "global.h"

typedef struct Unk12593C {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ char unk_10[0x4];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 unk_18;
} Unk12593C;

extern "C" {

void FUN_0012593c(Unk12593C* self) {
    self->unk_00 = 0;
    self->unk_0C = 0;
    self->unk_14 = 0;
    self->unk_18 = 1;
    self->unk_08 = 0;
    self->unk_04 = 0;
}
}
