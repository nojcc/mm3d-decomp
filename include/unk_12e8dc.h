// What FUN_0012e8dc reads a value's range from.
#ifndef MM3D_UNK_12E8DC_H
#define MM3D_UNK_12E8DC_H

#include "global.h"

typedef struct Unk12E8DC {
    /* 0x0 */ u16 unk_0;
    /* 0x2 */ u16 unk_2;
    /* 0x4 */ u16 unk_4;
    /* 0x6 */ u16 unk_6;
    /* 0x8 */ u16 unk_8;
    /* 0xA */ u16 unk_A;
    /* 0xC */ u8 type;
} Unk12E8DC;

extern "C" f32 FUN_0012e8dc(Unk12E8DC* self, s32 value); // 0x12E8DC

#endif
