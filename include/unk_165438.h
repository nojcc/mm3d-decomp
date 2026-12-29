// What a sound is started with, and FUN_00165438 that starts it.
#ifndef MM3D_UNK_165438_H
#define MM3D_UNK_165438_H

#include "global.h"

// A voice's settings, cleared when built.
struct Unk155188 {
    Unk155188(); // 0x155188

    /* 0x0 */ u8 unk_0;
    /* 0x1 */ u8 unk_1;
    /* 0x2 */ u8 unk_2;
    /* 0x3 */ u8 unk_3;
    /* 0x4 */ u8 unk_4;
    /* 0x5 */ u8 unk_5[2];
    /* 0x7 */ u8 unk_7;
    /* 0x8 */ u8 unk_8;
    /* 0x9 */ u8 unk_9;
    /* 0xA */ u8 unk_A;
    /* 0xB */ u8 unk_B[2];
}; // size = 0xD

// The part of the start information at +0x38, as far as its constructor writes it.
struct Unk165438Info38 {
    Unk165438Info38() : unk_00(0), unk_02(0), unk_38(1.0f), unk_3C(127), unk_3F(0), unk_40(-1) {
        memset(unk_3D, 0, sizeof(unk_3D));
    }

    /* 0x00 */ u16 unk_00;
    /* 0x02 */ u16 unk_02;
    /* 0x04 */ Unk155188 unk_04[4];
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ u8 unk_3C;
    /* 0x3D */ u8 unk_3D[2];
    /* 0x3F */ u8 unk_3F;
    /* 0x40 */ s32 unk_40;
}; // size = 0x44

// The part at +0x7C.
struct Unk165438Info7C {
    Unk165438Info7C() : unk_00(0), unk_04(0), unk_08(0), unk_09(-1) {
    }

    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ s8 unk_09;
}; // size = 0xC

// What a sound is started with (FUN_00165438's last argument).
struct Unk165438Info {
    Unk165438Info()
        : unk_00(0), unk_18(0), unk_1C(0), unk_20(-1), unk_24(-1), unk_28(-1), unk_2C(-1), unk_30(0), unk_34(0),
          unk_8C(0) {
    }

    /* 0x00 */ u32 unk_00; // which fields are set
    /* 0x04 */ char unk_04[0x8];
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ char unk_10[0x8];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ Unk165438Info38 unk_38;
    /* 0x7C */ Unk165438Info7C unk_7C;
    /* 0x88 */ char unk_88[0x4];
    /* 0x8C */ s32 unk_8C;
}; // size = 0x90

// Starts sound id into the handle.
struct Unk63B238;
extern "C" Unk165438Result FUN_00165438(Unk63B238* player, SeqPlayerHandle* handle, s32 id,
                                        Unk165438Info* info); // 0x165438

#endif
