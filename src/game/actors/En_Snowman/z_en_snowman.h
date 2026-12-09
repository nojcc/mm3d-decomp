// The Eeno, a snowman that throws snowballs. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Snowman/z_en_snowman.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_SNOWMAN_H
#define MM3D_Z_EN_SNOWMAN_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnSnowman;

typedef void (*EnSnowmanActionFunc)(struct EnSnowman*, PlayState*);

#define EN_SNOWMAN_GET_TYPE(thisx) ((thisx)->params)

#define EN_SNOWMAN_TYPE_LARGE 1
#define EN_SNOWMAN_TYPE_SPLIT 2
#define EN_SNOWMAN_TYPE_SMALL_SNOWBALL 3
#define EN_SNOWMAN_TYPE_LARGE_SNOWBALL 4

#define EN_SNOWMAN_GET_ATTACK_RANGE(thisx) (((thisx)->params >> 8) & 0xFF)

#define EENO_LIMB_MAX 9           // MM3D's skeleton
#define EENO_SNOW_PILE_LIMB_MAX 2 // MM3D's skeleton
#define EENO_LIMB_RIGHT_HAND 8    // MM3D's skeleton
#define EN_SNOWMAN_BODYPART_4 4
#define EN_SNOWMAN_BODYPART_MAX 9
#define BODYPART_NONE -1

#define EN_SNOWMAN_DMGEFF_NONE 0x0
#define EN_SNOWMAN_DMGEFF_STUN 0x1
#define EN_SNOWMAN_DMGEFF_MELT 0x2
#define EN_SNOWMAN_DMGEFF_LIGHT_ORB 0x4
#define EN_SNOWMAN_DMGEFF_ELECTRIC_STUN 0x5
#define EN_SNOWMAN_DMGEFF_HOOKSHOT 0xF

#define EN_SNOWMAN_COMBINE_STATE_NONE 0
#define EN_SNOWMAN_COMBINE_STATE_ACTIVE 1
#define EN_SNOWMAN_COMBINE_STATE_NO_ABSORPTION 2
#define EN_SNOWMAN_COMBINE_STATE_BEING_ABSORBED_OR_DONE 3

typedef struct EnSnowman {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x280 */ char unk_280[0x4];
    /* 0x284 */ SkelAnime snowPileSkelAnime;
    /* 0x30C */ char unk_30C[0x4];
    /* 0x310 */ SkelJoint jointTable[EENO_LIMB_MAX];
    /* 0x4E4 */ SkelJoint morphTable[EENO_LIMB_MAX];
    /* 0x6B8 */ SkelJoint snowPileJointTable[EENO_SNOW_PILE_LIMB_MAX];
    /* 0x720 */ SkelJoint snowPileMorphTable[EENO_SNOW_PILE_LIMB_MAX];
    /* 0x788 */ void* snowballModels[3]; // MM3D's: FUN_004ee530's, the models of sSnowballDLs' indices
    /* 0x794 */ MtxF snowballMtx;        // MM3D's: the right hand's matrix, moved to the held snowball
    /* 0x7C4 */ EnSnowmanActionFunc actionFunc;
    /* 0x7C8 */ char unk_7C8[0x4];
    /* 0x7CC */ u8 isHoldingSnowball;
    /* 0x7CD */ u8 combineState;
    /* 0x7CE */ u8 turningOnSteepSlope;
    /* 0x7CF */ u8 drawDmgEffType;
    /* 0x7D0 */ union {
        s16 timer;
        s16 snowballsToThrowBeforeIdling;
    } work;
    /* 0x7D2 */ s16 snowPileTargetRotY;
    /* 0x7D4 */ s16 combineTimer;
    /* 0x7D6 */ char unk_7D6[0x2];
    /* 0x7D8 */ f32 eenoScale;
    /* 0x7DC */ union {
        f32 frameToStartHoldingSnowball;
        f32 frameToThrowSnowball;
        f32 targetScaleDuringCombine;
    } fwork;
    /* 0x7E0 */ f32 attackRange;
    /* 0x7E4 */ f32 drawDmgEffAlpha;
    /* 0x7E8 */ f32 drawDmgEffScale;
    /* 0x7EC */ Vec3f combinePos;
    /* 0x7F8 */ Vec3f snowballPos;
    /* 0x804 */ Vec3f bodyPartsPos[EN_SNOWMAN_BODYPART_MAX];
    /* 0x870 */ ColliderCylinder collider;
} EnSnowman;

#define NA_SE_EN_YMAJIN_HOLD_SNOW 0x10005AC      // MM3D's id
#define NA_SE_EN_YMAJIN_MINI_HOLD 0x10005CF      // MM3D's id
#define NA_SE_EN_YMAJIN_MINI_THROW 0x10005D0     // MM3D's id
#define NA_SE_EN_YMAJIN_MOVE 0x10005D1           // MM3D's id
#define NA_SE_EN_YMAJIN_MINI_MOVE 0x10005D2      // MM3D's id
#define NA_SE_EN_YMAJIN_SURFACE 0x10005D3        // MM3D's id
#define NA_SE_EN_YMAJIN_HIDE 0x10005D4           // MM3D's id
#define NA_SE_EN_YMAJIN_SPLIT 0x10005D5          // MM3D's id
#define NA_SE_EN_YMAJIN_THROW 0x10006B9          // MM3D's id
#define NA_SE_EN_YMAJIN_DEAD_BREAK 0x10005D7     // MM3D's id
#define NA_SE_EN_YMAJIN_UNITE 0x10005D6          // MM3D's id
#define NA_SE_EV_SNOWBALL_BROKEN 0x100034B       // MM3D's id
#define NA_SE_EV_SMALL_SNOWBALL_BROKEN 0x1000353 // MM3D's id

#define OBJECT_SNOWMAN 0x1C4   // MM3D's id
#define TATL_HINT_ID_EENO 0x14 // MM3D's hint id

#define ACTOR_EN_SNOWMAN 0x176 // mm's 0x1E6

// mm's gEenoEmergeAnim as the index that MM3D's Animation_GetLastFrame (FUN_00240c08) takes.
#define EENO_ANIM_EMERGE ((struct AnimationHeader*)6)

extern struct AnimationHeader* gEenoEmergeAnim;              // 0x006250E4, a handle
extern struct AnimationHeader* gEenoIdleAnim;                // 0x006250E8, a handle
extern struct AnimationHeader* gEenoLargeSnowballCreateAnim; // 0x006250EC, a handle
extern struct AnimationHeader* gEenoLargeSnowballThrowAnim;  // 0x006250F0, a handle
extern struct AnimationHeader* gEenoSmallSnowballCreateAnim; // 0x006250F4, a handle
extern struct AnimationHeader* gEenoThrowAnim;               // 0x006250F8, a handle
extern struct AnimationHeader* gEenoSnowPileMoveAnim;        // 0x00625100, a handle

// mm's gEenoSnowPileMoveAnim as the index EnSnowman_Init gives FUN_004c3b88.
#define EENO_SNOW_PILE_ANIM_MOVE ((struct AnimationHeader*)3)

void EnSnowman_ThrowSnowball(EnSnowman* self, PlayState* play);                   // 0x2732DC
void EnSnowman_SetupSplitDoNothing(EnSnowman* self);                              // 0x336400
void EnSnowman_ReadySnowball(EnSnowman* self, PlayState* play);                   // 0x3BAE94
void EnSnowman_Melt(EnSnowman* self, PlayState* play);                            // 0x55D9DC
void EnSnowman_Submerge(EnSnowman* self, PlayState* play);                        // 0x55A088
void EnSnowman_DrawSnowPile(Actor* thisx, PlayState* play);                       // 0x4DAB48
void EnSnowman_Combine(EnSnowman* self, PlayState* play);                         // 0x335108
void EnSnowman_SetupSubmerge(EnSnowman* self, PlayState* play);                   // 0x2FD350
void FUN_00251184(EnSnowman* self, PlayState* play);                              // 0x251184
void EnSnowman_Kill(EnSnowman* self, PlayState* play);                            // 0x22A4C4
void EnSnowman_Idle(EnSnowman* self, PlayState* play);                            // 0x56ED44
void EnSnowman_Emerge(EnSnowman* self, PlayState* play);                          // 0x2703A4
void EnSnowman_MoveSnowPile(EnSnowman* self, PlayState* play);                    // 0x2FD5A4
void EnSnowman_SetupMoveSnowPile(EnSnowman* self);                                // 0x413D44
void EnSnowman_SetupReadySnowball(EnSnowman* self);                               // 0x48FF78
void EnSnowman_Damaged(EnSnowman* self, PlayState* play);                         // 0x2790E0
void EnSnowman_Dead(EnSnowman* self, PlayState* play);                            // 0x550200
void EnSnowman_CreateSplitEeno(EnSnowman* self, Vec3f* basePos, s32 yRot);        // 0x3C237C
void EnSnowman_SpawnBigSnowballFragmentEffects(EnSnowman* self, PlayState* play); // 0x4EF5D4
void EnSnowman_SetupCombine(EnSnowman* self, PlayState* play, Vec3f* combinePos); // 0x443280
void EnSnowman_SpawnCircularDustEffect(EnSnowman* self, PlayState* play);         // 0x44AA5C
void EnSnowman_Draw(Actor* thisx, PlayState* play);                               // 0x45E874
void EnSnowman_Init(Actor* thisx, PlayState* play);                               // 0x402560
void EnSnowman_Destroy(Actor* thisx, PlayState* play);                            // 0x402B08
void EnSnowman_UpdateSnowball(Actor* thisx, PlayState* play);                     // 0x4DA944
void EnSnowman_DrawSnowball(Actor* thisx, PlayState* play);                       // 0x4DA918
void EnSnowman_PostLimbDraw(void* arg0, s32 limbIndex, MtxF* mtx, Actor* thisx);  // 0x388CD4

#ifdef __cplusplus
}
#endif

#endif
