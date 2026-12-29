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
    /* 0x284 */ SkelJoint jointTable[4];
    /* 0x354 */ SkelJoint morphTable[4];
    /* 0x424 */ void (*actionFunc)(struct EnPr2*, PlayState*);
    /* 0x428 */ s16 pathIndex;
    /* 0x42A */ char unk_42A[0x2];
    /* 0x42C */ struct Path* path;
    /* 0x430 */ s32 waypoint;
    /* 0x434 */ s16 state;
    /* 0x436 */ s16 bubbleToggle;
    /* 0x438 */ s16 mainTimer;
    /* 0x43A */ s16 idleTimer;
    /* 0x43C */ s16 targetingTimer;
    /* 0x43E */ s16 returnHomeTimer;
    /* 0x440 */ s16 type;
    /* 0x442 */ char unk_442[0xA];
    /* 0x44C */ s16 primColor;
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
    /* 0x470 */ s32 animIndex;
    /* 0x474 */ char unk_474[0x4];
    /* 0x478 */ s32 dropID;
    /* 0x47C */ Vec3f waypointPos;
    /* 0x488 */ Vec3f newHome;
    /* 0x494 */ char unk_494[0x4D0 - 0x494];
    /* 0x4D0 */ ColliderCylinder collider;
} EnPr2;

#define PR2_TYPE_PASSIVE 0
#define PR2_TYPE_SPAWNED 1
#define PR2_TYPE_RESIDENT 2
#define PR2_TYPE_PATHING 3
#define PR2_TYPE_BROKEN 10
#define PR2_STATE_PATHING 0
#define PR2_STATE_IDLE 1

void EnPr2_Idle(EnPr2* self, PlayState* play);       // the action EnPr2_SetupIdle sets
void EnPr2_FollowPath(EnPr2* self, PlayState* play); // 0x304C00
void EnPr2_SetupDie(EnPr2* self);                    // 0x2F980C
void EnPr2_Destroy(Actor* thisx, PlayState* play);   // 0x327C30
void EnPr2_SetupIdle(EnPr2* self);                   // 0x3045CC
void EnPr2_HandleYaw(EnPr2* self, s16 yaw);          // 0x542414
void EnPr2_Attack(EnPr2* self, PlayState* play);     // 0x275A0C

#define ENPR2_GET_TYPE(thisx) ((thisx)->params & 0xF)
#define ENPR2_GET_AGRO_DISTANCE(thisx) (((thisx)->params >> 4) & 0xFF)
#define ENPR2_GETZ_DROP_ID(thisx) ((thisx)->world.rot.z)
#define ENPR2_GETY_PARENT_DROP_ID(parent) ((parent)->world.rot.y)
#define ENPR2_GETZ_PARENT_AGRO_DISTANCE(parent) ((parent)->world.rot.z)
#define ENPR2_PATH_INDEX_NONE 0x3F

// mm's sDropTables, which EnPr2_Die reads, is between sCylinderInit and these three.
extern struct AnimationHeader* D_006817D0[3]; // mm's sAnimations
extern f32 D_006817DC[3];                     // the play speeds
extern f32 D_006817E8[3];                     // the morph frames

#ifdef __cplusplus
}
#endif

#endif
