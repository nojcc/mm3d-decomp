// An actor whose type is not known, as far as FUN_00491be4, FUN_00491bf8 and FUN_00513630 read it.
#ifndef MM3D_UNK_491BF8_H
#define MM3D_UNK_491BF8_H

#include "global.h"

struct Unk491BF8;

typedef void (*Unk491BF8Func)(struct Unk491BF8* self, PlayState* play);

struct Unk491BF8Part {
    /* 0x00 */ char unk_00[0x26];
    /* 0x26 */ Vec3s target;
    /* 0x2C */ s16 unk_2C;
    /* 0x2E */ char unk_2E[2];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ char unk_34[0xE];
    /* 0x42 */ s16 unk_42;
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ s16 unk_48;
}; // size = 0x4C

struct Unk491BF8 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[4];
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x288 */ char unk_288[0xC18];
    /* 0xEA0 */ u8 unk_EA0;
    /* 0xEA1 */ char unk_EA1[0x5B];
    /* 0xEFC */ Unk491BF8Func actionFunc;
    /* 0xF00 */ s16 timer;
    /* 0xF02 */ char unk_F02[0x12];
    /* 0xF14 */ s16 yaw;
    /* 0xF16 */ char unk_F16[0x1E];
    /* 0xF34 */ Unk491BF8Part part;
    /* 0xF80 */ s16 unk_F80;
}; // size = 0xF84

extern "C" {
void FUN_004915bc(Unk491BF8* self);                  // 0x4915BC: animation 3, then the action 0x3BEB18
void FUN_004af9b8(Unk491BF8* self, PlayState* play); // 0x4AF9B8
}

extern Actor* D_00679F78; // the actor FUN_004e2d64 stores each frame (0x4E2DA8)

#endif
