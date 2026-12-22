/* armcc 5.04 b82 matched TU. */
/* FUN_0060c6bc (0x60C6BC): looks up entry 0 of the table at +0x18 with FUN_001bd83c and returns whether its second
 * byte is 1. FUN_0060ea20 (0x60EA20): looks up entry 9 of the table at +4 with FUN_001bd83c and returns the address
 * its offset and the word there give, or D_006B0984 when there is none. Written from the game's code. */
#include "global.h"

typedef struct Unk60C6BC {
    /* 0x0 */ char unk_0[0x18];
    /* 0x18 */ u32 unk_18;
} Unk60C6BC;

typedef struct Unk60EA20 {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ u32 unk_4;
} Unk60EA20;

extern "C" {

s32 FUN_001bd83c(u32* p, u32* out, s32 key); // 0x1BD83C

bool FUN_0060c6bc(Unk60C6BC* self) {
    u32 value;

    if (!FUN_001bd83c(&self->unk_18, &value, 0)) {
        return 0;
    }
    return (u8)(value >> 8) == 1;
}

extern char D_006B0984;
s32 FUN_001bd83c(u32* p, u32* out, s32 key); // 0x1BD83C

void* FUN_0060ea20(Unk60EA20* self) {
    u32 offset;
    u8* p;

    if (!FUN_001bd83c(&self->unk_4, &offset, 9)) {
        return &D_006B0984;
    }
    p = (u8*)self + offset;
    return p + *(u32*)(p + 4);
}
}
