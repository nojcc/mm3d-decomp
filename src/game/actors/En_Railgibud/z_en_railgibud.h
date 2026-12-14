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

// MM3D's offsets.
typedef struct EnRailgibud {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x58];
    /* 0x250 */ SkelAnime skelAnime;
    /* 0x2D8 */ char unk_2D8[0x1];
    /* 0x2D9 */ u8 unk_2D9; // MM3D's: cleared with the change to the walk
    /* 0x2DA */ char unk_2DA[0x2];
    /* 0x2DC */ EnRailgibudActionFunc actionFunc;
    /* 0x2E0 */ char unk_2E0[0xBC];
    /* 0x39C */ Vec3s* pathPoints;
    /* 0x3A0 */ s32 currentPoint;
    /* 0x3A4 */ s32 pathCount;
    /* 0x3A8 */ char unk_3A8[0x6F0];
    /* 0xA98 */ Vec3s headRot;
    /* 0xA9E */ Vec3s torsoRot;
    /* 0xAA4 */ s16 shouldWalkForward; // only used by the "main" Gibdo
    /* 0xAA6 */ char unk_AA6[0x4];
    /* 0xAAA */ s16 headShakeTimer; // mm's is in a union of timers
} EnRailgibud;

#define EN_RAILGIBUD_ANIM_IDLE 9
#define EN_RAILGIBUD_ANIM_WALK 10

extern AnimationInfo sEnRailgibudAnimationInfo[]; // 0x00681F94, mm's sAnimationInfo

void EnRailgibud_Cutscene_Update(Actor* thisx, PlayState* play);           // 0x3A69F0
void EnRailgibud_TurnAwayAndShakeHead(EnRailgibud* self, PlayState* play); // 0x3A5148
void EnRailgibud_WalkToHome(EnRailgibud* self, PlayState* play);           // 0x430DC0
void EnRailgibud_AttemptPlayerFreeze(EnRailgibud* self, PlayState* play);  // 0x3A4F68
void EnRailgibud_WalkInCircles(EnRailgibud* self, PlayState* play);        // 0x482474
// mm's EnRailgibud_GrabFail; the game has two copies of its code (FUN_00483338, EnTalkGibud's).
void FUN_0045d990(EnRailgibud* self, PlayState* play); // 0x45D990

#ifdef __cplusplus
}
#endif

#endif
