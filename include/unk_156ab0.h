// A pair of buffers and which one is current (FUN_00156ab0 flips it).
#ifndef MM3D_UNK_156AB0_H
#define MM3D_UNK_156AB0_H

#include "global.h"

typedef struct Unk156AB0 {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ u8* unk_04[2];
    /* 0x0C */ u32 unk_0C;
    /* 0x10 */ char unk_10[0x4];
    /* 0x14 */ s32 unk_14; // 0 or 1
    /* 0x18 */ u8 unk_18;
} Unk156AB0;

extern "C" {
void FUN_00156ab0(Unk156AB0* self);            // 0x156AB0
u8* FUN_0015aa4c(Unk156AB0* self, s32 offset); // 0x15AA4C
}

#endif
