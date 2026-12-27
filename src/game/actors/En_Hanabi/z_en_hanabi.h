// The fireworks actor. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Hanabi/z_en_hanabi.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_HANABI_H
#define MM3D_Z_EN_HANABI_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnHanabi;

typedef void (*EnHanabiActionFunc)(struct EnHanabi*, PlayState*);

typedef struct EnHanabiStruct {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 unk_02;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ Vec3f unk_08;
    /* 0x14 */ Vec3f unk_14;
    /* 0x20 */ Vec3f unk_20;
    /* 0x2C */ s16 unk_2C; // MM3D's
} EnHanabiStruct;          // size = 0x30

typedef struct EnHanabi {
    /* 0x0000 */ Actor actor;
    /* 0x01F8 */ char unk_01F8[0x4];
    /* 0x01FC */ EnHanabiStruct particles[198];
    /* 0x271C */ char unk_271C[0x68];
    /* 0x2784 */ EnHanabiActionFunc actionFunc;
    /* 0x2788 */ char unk_2788[0xC];
    /* 0x2794 */ s16 unk_2794; // MM3D's: given to each new particle, then counted on mod 3
} EnHanabi;

extern Vec3s D_80B23AA0[66]; // 0x00678784

// mm's func_80B236C8 takes (this, play); MM3D's is passed a third argument, 0 here.
void func_80B236C8(EnHanabi* self, PlayState* play, s32 arg2); // 0x591AA4
void func_80B23894(EnHanabi* self, PlayState* play);           // 0x540F8C
// MM3D's takes the actor too.
s32 func_80B22C80(Vec3f* arg0, EnHanabiStruct* arg1, f32 arg2, EnHanabi* self); // 0x3E2A24
void func_80B238D4(EnHanabi* self, PlayState* play);                            // 0x288AA0

#ifdef __cplusplus
}
#endif

#endif
