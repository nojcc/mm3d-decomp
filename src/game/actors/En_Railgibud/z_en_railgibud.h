// The Music Box House's patrolling Gibdos. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Railgibud/z_en_railgibud.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_RAILGIBUD_H
#define MM3D_Z_EN_RAILGIBUD_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnRailgibud;

typedef void (*EnRailgibudActionFunc)(struct EnRailgibud*, PlayState*);

// MM3D's offsets. mm's shouldWalkForward and grabState do not sit between torsoRot and the timer in MM3D.
typedef struct EnRailgibud {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x58];
    /* 0x250 */ SkelAnime skelAnime;
    /* 0x2D8 */ char unk_2D8[0x1];
    /* 0x2D9 */ u8 unk_2D9; // MM3D's: cleared with the change to the walk
    /* 0x2DA */ char unk_2DA[0x2];
    /* 0x2DC */ EnRailgibudActionFunc actionFunc;
    /* 0x2E0 */ char unk_2E0[0x7BA];
    /* 0xA9A */ Vec3s headRot;
    /* 0xAA0 */ Vec3s torsoRot;
    /* 0xAA6 */ s16 headShakeTimer; // mm's is in a union of timers
} EnRailgibud;

#define EN_RAILGIBUD_ANIM_WALK 10

extern AnimationInfo sEnRailgibudAnimationInfo[]; // 0x00684F90, mm's sAnimationInfo

void EnRailgibud_TurnAwayAndShakeHead(EnRailgibud* self, PlayState* play); // 0x3D5CF8
void EnRailgibud_GrabFail(EnRailgibud* self, PlayState* play);             // 0x483338

#ifdef __cplusplus
}
#endif

#endif
