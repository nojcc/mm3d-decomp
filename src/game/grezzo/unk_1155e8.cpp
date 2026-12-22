/* armcc 5.04 b82 matched TU. */
/* FUN_001155e8 (0x1155E8): a constructor: no turn, no offset, a scale of 1, and its first settings. Written from the
 * game's code. */
#include "global.h"

struct Unk1155E8Vec {
    Unk1155E8Vec(f32 x, f32 y, f32 z) : x(x), y(y), z(z) {
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size = 0xC

struct Unk1155E8 {
    Unk1155E8();

    /* 0x00 */ f32 mtx[3][4];
    /* 0x30 */ Unk1155E8Vec unk_30;
    /* 0x3C */ Unk1155E8Vec unk_3C;
    /* 0x48 */ Unk1155E8Vec unk_48;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ bool unk_60;
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ s32 unk_68;
}; // size = 0x6C

Unk1155E8::Unk1155E8()
    : unk_30(0.0f, 0.0f, 0.0f), unk_3C(0.0f, 0.0f, 0.0f), unk_48(1.0f, 1.0f, 1.0f), unk_54(0), unk_58(0.5f),
      unk_5C(1.0f), unk_60(true), unk_64(0), unk_68(0) {
    mtx[0][0] = mtx[0][1] = mtx[0][2] = mtx[0][3] = mtx[1][0] = mtx[1][1] = mtx[1][2] = mtx[1][3] = mtx[2][0] =
        mtx[2][1] = mtx[2][2] = mtx[2][3] = 0.0f;
}
