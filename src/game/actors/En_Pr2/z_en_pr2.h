// The Skullfish. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Pr2/z_en_pr2.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_PR2_H
#define MM3D_Z_EN_PR2_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnPr2;

typedef struct EnPr2 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x436 - 0x284];
    /* 0x436 */ s16 bubbleToggle;
    /* 0x438 */ s16 mainTimer;
    /* 0x43A */ s16 idleTimer;
    /* 0x43C */ s16 targetingTimer;
    /* 0x43E */ s16 returnHomeTimer;
    /* 0x440 */ s16 type;
    /* 0x442 */ char unk_442[0xC];
    /* 0x44E */ s16 yawTowardsWaypoint;
    /* 0x450 */ s16 wallCollisionAngleAdjustment;
    /* 0x452 */ s16 wallCollisionCounter;
    /* 0x454 */ s16 alpha;
    /* 0x456 */ char unk_456[0x2];
    /* 0x458 */ f32 animEndFrame;
    /* 0x45C */ f32 slowLimbYaw;
    /* 0x460 */ f32 waterSurfaceHeight;
    /* 0x464 */ f32 scale;
    /* 0x468 */ f32 agroDistance;
    /* 0x46C */ f32 randomTargetHeightOffset;
    /* 0x470 */ char unk_470[0xC];
    /* 0x47C */ Vec3f waypointPos;
    /* 0x488 */ Vec3f newHome;
    /* 0x494 */ char unk_494[0x4D0 - 0x494];
    /* 0x4D0 */ ColliderCylinder collider;
} EnPr2;

#define PR2_TYPE_PASSIVE 0
#define PR2_TYPE_SPAWNED 1
#define PR2_TYPE_RESIDENT 2
#define PR2_TYPE_BROKEN 10

void EnPr2_Destroy(Actor* thisx, PlayState* play); // 0x327C30
void EnPr2_SetupIdle(EnPr2* self);                 // 0x3045CC
void EnPr2_HandleYaw(EnPr2* self, s16 yaw);        // 0x542414
void EnPr2_Attack(EnPr2* self, PlayState* play);   // 0x275A0C

#ifdef __cplusplus
}
#endif

#endif
