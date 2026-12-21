/* FUN_0015acd0 (0x15ACD0): 85 less (+0xB68 times 4 plus +0xB6C) of an object whose class has no header, and
 * FUN_0015ace8 (0x15ACE8), which inlines it: -1 when that is below the count, else 96 less +0xB6C and the count
 * (0x144C74 and 0x144EE8 call them). Written from the game's code: no zeldaret counterpart. */
#include "global.h"

typedef struct Unk15ACD0 {
    /* 0x000 */ char unk_000[0xB68];
    /* 0xB68 */ s32 unk_B68;
    /* 0xB6C */ s32 unk_B6C;
} Unk15ACD0;

extern "C" s32 FUN_0015acd0(Unk15ACD0* self) {
    return 85 - (self->unk_B68 * 4 + self->unk_B6C);
}

extern "C" s32 FUN_0015ace8(Unk15ACD0* self, u32 count) {
    if ((u32)FUN_0015acd0(self) < count) {
        return -1;
    }
    return 96 - self->unk_B6C - count;
}
