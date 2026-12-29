// The object that FUN_002fb994 and FUN_003b8094 update: an actor with a cylinder. Its actor is not identified;
// FUN_0038a66c (0x38A66C) runs its action.
#ifndef MM3D_UNK_2FB994_H
#define MM3D_UNK_2FB994_H

#include "z3Dactor.h"
#include "z3Dcollision.h"

typedef struct Unk2FB994 {
    /* 0x0000 */ Actor actor;
    /* 0x01F8 */ void* action;
    /* 0x01FC */ char unk_01FC[0x6];
    /* 0x0202 */ u8 unk_0202;
    /* 0x0204 */ s16 timers[3];
    /* 0x020A */ char unk_020A[0x6];
    /* 0x0210 */ s16 unk_0210;
    /* 0x0212 */ s16 unk_0212;
    /* 0x0214 */ char unk_0214[0x54F0];
    /* 0x5704 */ ColliderCylinder collider;
    /* 0x575C */ char unk_575C[0x10C];
    /* 0x5868 */ f32 pushX;
    /* 0x586C */ f32 pushZ;
    /* 0x5870 */ char unk_5870[0x6];
    /* 0x5876 */ u8 unk_5876;
    /* 0x5877 */ u8 unk_5877;
} Unk2FB994;

extern "C" void FUN_002fb994(Unk2FB994* self, struct PlayState* play); // 0x2FB994

#endif
