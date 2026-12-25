// The aliens' night actors. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Invadepoh/z_en_invadepoh.h, as far as it is used.
#ifndef MM3D_Z_EN_INVADEPOH_H
#define MM3D_Z_EN_INVADEPOH_H

#include "global.h"

typedef struct EnInvadepohFaceFrames {
    /* 0x0 */ s8* texIndex;
    /* 0x4 */ s8 count;
} EnInvadepohFaceFrames;

typedef struct EnInvadepohFaceAnimBase {
    /* 0x0 */ s8 type;
    /* 0x4 */ EnInvadepohFaceFrames* frames;
} EnInvadepohFaceAnimBase; // size = 0x8

typedef struct EnInvadepohFaceAnimInfo {
    /* 0x0 */ EnInvadepohFaceAnimBase** animations;
    /* 0x4 */ s8 type;
    /* 0x8 */ EnInvadepohFaceAnimBase* curAnim;
    /* 0xC */ s16 delayTimer;
    /* 0xE */ s8 curFrame;
    /* 0xF */ s8 curTexIndex;
} EnInvadepohFaceAnimInfo; // size = 0x10

typedef struct EnInvadepohModelInfo {
    /* 0x00 */ EnInvadepohFaceAnimInfo eyeAnim;
    /* 0x10 */ EnInvadepohFaceAnimInfo mouthAnim;
    /* 0x20 */ Vec3s headRot;
    /* 0x26 */ Vec3s headRotTarget;
    /* 0x2C */ s16 headRotMaxStep;
    /* 0x30 */ f32 headRotStepScale;
    /* 0x34 */ f32 torsoRotScaleY;
    /* 0x38 */ f32 torsoRotScaleTargetY;
    /* 0x3C */ f32 torsoRotScaleStepY;
    /* 0x40 */ s16 torsoRotX;
    /* 0x42 */ s16 torsoTargetRotX;
    /* 0x44 */ f32 torsoRotStepScale;
    /* 0x48 */ s16 torsoRotMaxStep;
} EnInvadepohModelInfo; // size = 0x4C

typedef void (*EnInvadepohFaceAnimFunc)(EnInvadepohFaceAnimInfo*, EnInvadepohFaceAnimBase**);

extern EnInvadepohFaceAnimFunc D_0067A0A0[]; // mm's sFaceAnimUpdateFuncs, by the animation's type

#endif
