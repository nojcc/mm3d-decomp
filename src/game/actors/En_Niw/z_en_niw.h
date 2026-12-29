// The cucco. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Niw/z_en_niw.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_NIW_H
#define MM3D_Z_EN_NIW_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnNiw;

#define ACTOR_EN_ATTACK_NIW 0x79 // mm's 0xAA

// The skeleton's animations, by index.
#define NIW_SKELANIM_IDLE ((struct AnimationHeader*)1)     // mm's gNiwIdleAnim, in EnNiw_SetupIdle
#define NIW_SKELANIM_RUN_AWAY ((struct AnimationHeader*)2) // mm's gNiwIdleAnim, in EnNiw_SetupRunAway

typedef void (*EnNiwActionFunc)(struct EnNiw*, PlayState*);

typedef enum NiwAnimationIndex {
    /* 0 */ NIW_ANIM_STILL,
    /* 1 */ NIW_ANIM_HEAD_PECKING,
    /* 2 */ NIW_ANIM_PECKING_AND_WAVING,
    /* 3 */ NIW_ANIM_PECKING_AND_FORFLAPPING,
    /* 4 */ NIW_ANIM_FREEZE,
    /* 5 */ NIW_ANIM_PECKING_SLOW_FORFLAPPING
} NiwAnimationIndex;

typedef enum NiwState {
    /* 0 */ NIW_STATE_IDLE,
    /* 1 */ NIW_STATE_ANGRY1, // 1/2/3 are stages of summoning cucco storm
    /* 2 */ NIW_STATE_ANGRY2,
    /* 3 */ NIW_STATE_ANGRY3,
    /* 4 */ NIW_STATE_HELD,
    /* 5 */ NIW_STATE_FALLING,
    /* 6 */ NIW_STATE_SWIMMING,
    /* 7 */ NIW_STATE_RUNNING,
    /* 8 */ NIW_STATE_HOPPING
} NiwState;

typedef enum NiwType {
    /* 0 */ NIW_TYPE_REGULAR,
    /* 1 */ NIW_TYPE_UNK1,
    /* 2 */ NIW_TYPE_HELD
} NiwType;

#define NIW_LIMB_MAX 9

typedef struct EnNiw {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ SkelJoint jointTable[NIW_LIMB_MAX];
    /* 0x458 */ SkelJoint morphTable[NIW_LIMB_MAX];
    /* 0x62C */ void* featherModels[20]; // MM3D's: func_003B9C2C's
    /* 0x67C */ EnNiwActionFunc actionFunc;
    /* 0x680 */ s16 unkTimer24C;
    /* 0x682 */ s16 unkTimer24E;
    /* 0x684 */ union {
        s16 hopTimer;        // every 3 frames while running/idling
        s16 swimRippleTimer; // how often swimming cucco spawns ripples
        s16 heldTimer;       // timer until updating unk29E
    };
    /* 0x686 */ union {
        s16 hoppingTimer;          // hopping after being thrown before running
        s16 attackNiwSpawnTimer;   // delay between re-attempting to spawn more attack_niw
        s16 runningDirectionTimer; // delay between direction changes when running
        s16 cuccoStormTimer;       // delay between stages of summoning the storm
    };
    /* 0x688 */ s16 runAwayTimer;
    /* 0x68A */ s16 sfxTimer1;
    /* 0x68C */ char unk_68C[0x2];
    /* 0x68E */ s16 yawTimer; // every 70 frames rechecks yawToPlayer
    /* 0x690 */ char unk_690[0x4];
    /* 0x694 */ f32 targetLimbRots[10];
    /* 0x6BC */ char unk_6BC[0x2];
    /* 0x6BE */ s16 niwState;
    /* 0x6C0 */ s16 attackNiwCount;
    /* 0x6C2 */ s16 unk292;
    /* 0x6C4 */ char unk_6C4[0x2];
    /* 0x6C6 */ s16 unkToggle296;
    /* 0x6C8 */ s16 unk298;
    /* 0x6CA */ s16 isRunningRight; // toggle (direction cucco is turning while running)
    /* 0x6CC */ s16 nextAnimIndex;
    /* 0x6CE */ s16 unk29E; // three states 0/1/2
    /* 0x6D0 */ s16 isStormActive;
    /* 0x6D2 */ s16 niwType;
    /* 0x6D4 */ s16 unk_6D4; // MM3D's
    /* 0x6D6 */ char unk_6D6[0x2];
    /* 0x6D8 */ Vec3f unk2A4;
    /* 0x6E4 */ Vec3f unk2B0;
    /* 0x6F0 */ Vec3f unk2BC; // init from data (90000 on all three)
    /* 0x6FC */ char unk_6FC[0x20];
    /* 0x71C */ s16 yawTowardsPlayer;
    /* 0x71E */ char unk_71E[0x2];
    /* 0x720 */ s16 unk2EC;
    /* 0x722 */ char unk_722[0x12];
    /* 0x734 */ f32 unk300;
    /* 0x738 */ f32 unk304;
    /* 0x73C */ f32 unk308;
    /* 0x740 */ char unk_740[0x4];
    /* 0x744 */ ColliderCylinder collider;
} EnNiw;

extern f32 sEnNiwRunningAngles[];               // 0x0067F52C, mm's sRunningAngles
extern ColliderCylinderInit sEnNiwCylinderInit; // 0x0067F538, mm's sCylinderInit
extern InitChainEntry sEnNiwInitChain[];        // 0x0067F570, EnNiw_Init's sInitChain in mm

void EnNiw_Init(Actor* thisx, PlayState* play);                           // 0x325D60
void EnNiw_Upset(EnNiw* self, PlayState* play);                           // 0x4ADAC8
void EnNiw_SpawnAttackNiw(EnNiw* self, PlayState* play);                  // 0x3334B0
void EnNiw_AnimateWingHead(EnNiw* self, PlayState* play, s16 animIndex);  // 0x3C0834
void EnNiw_SetupIdle(EnNiw* self);                                        // 0x30CC40
void EnNiw_Idle(EnNiw* self, PlayState* play);                            // 0x5739E0
void EnNiw_UpdateRunning(EnNiw* self, PlayState* play, s32 isStormCucco); // 0x2D8070
void EnNiw_Held(EnNiw* self, PlayState* play);                            // 0x27C6F0
void EnNiw_Thrown(EnNiw* self, PlayState* play);                          // 0x413A0C
void EnNiw_Swimming(EnNiw* self, PlayState* play);                        // 0x33E858
void EnNiw_CuccoStorm(EnNiw* self, PlayState* play);                      // 0x3E7D90
void EnNiw_SetupCuccoStorm(EnNiw* self, PlayState* play);                 // 0x33E240
void EnNiw_RunAway(EnNiw* self, PlayState* play);                         // 0x2A8A20
void EnNiw_LandBeforeIdle(EnNiw* self, PlayState* play);                  // 0x44395C

static inline void EnNiw_SetupRunAway(EnNiw* self) {
    FUN_0046bf8c(&self->skelAnime, NIW_SKELANIM_RUN_AWAY, 1.0f, 0.0f,
                 FUN_00240c08(&self->skelAnime, NIW_SKELANIM_RUN_AWAY), ANIMMODE_LOOP, -10.0f);
    self->isRunningRight = Rand_ZeroFloat(1.99f);
    self->actor.speed = 4.0f;
    self->niwState = NIW_STATE_RUNNING;
    self->actionFunc = EnNiw_RunAway;
}

#ifdef __cplusplus
}
#endif

#endif
