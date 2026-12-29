// Goht. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, src/overlays/actors/ovl_Boss_Hakugin/z_boss_hakugin.h,
// as far as the functions in this repository read it.
#ifndef MM3D_Z_BOSS_HAKUGIN_H
#define MM3D_Z_BOSS_HAKUGIN_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum GohtRockEffectType {
    /* 0 */ GOHT_ROCK_EFFECT_TYPE_BOULDER,
    /* 1 */ GOHT_ROCK_EFFECT_TYPE_STALACTITE
} GohtRockEffectType;

typedef struct GohtRockEffect {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ Vec3f velocity;
    /* 0x18 */ s16 timer;
    /* 0x1A */ s16 type; // See GohtRockEffectType
    /* 0x1C */ Vec3s rot;
    /* 0x24 */ f32 scale;
    /* 0x28 */ f32 unk_28;    // MM3D's own: EnHakurock_AddRockEffect sets it from its arg4
    /* 0x2C */ Model* unk_2C; // MM3D's own: FUN_00513d28 starts something for the effect only while it is NULL
} GohtRockEffect;             // size = 0x30 (mm's 0x28)

#define GOHT_ROCK_EFFECT_COUNT 90   // mm's 180
#define GOHT_CRUSHING_ROCK_COUNT 36 // mm's; MM3D draws them from rockEffects

typedef struct GohtMalfunctionEffect {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ char unk_0C[0x8];
} GohtMalfunctionEffect; // size = 0x14

#define GOHT_MALFUNCTION_NUM_TYPES 5
#define GOHT_MALFUNCTION_EFFECTS_PER_TYPE 15

typedef struct GohtLightningSegment {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ s16 alpha;
    /* 0x0E */ Vec3s rot;
    /* 0x14 */ ColliderTris collider;
    /* 0x34 */ ColliderTrisElement colliderElements[1];
} GohtLightningSegment; // size = 0x90

#define GOHT_LIGHTNING_SEGMENT_COUNT 20

typedef enum GohtDirection {
    /* -1 */ GOHT_DIRECTION_COUNTERCLOCKWISE = -1,
    /*  1 */ GOHT_DIRECTION_CLOCKWISE = 1
} GohtDirection;

struct BossHakugin;

typedef void (*BossHakuginActionFunc)(struct BossHakugin*, PlayState*);

typedef struct BossHakugin {
    /* 0x0000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x288 */ BossHakuginActionFunc actionFunc;
    /* 0x28C */ u8 lightningHitSomething;
    /* 0x28D */ u8 preventBoulderSpawnCount;
    /* 0x28E */ u8 preventStalactiteSpawnCount;
    /* 0x28F */ char unk_28F[0x2];
    /* 0x291 */ u8 malfunctionEffectIndex;
    /* 0x292 */ char unk_292[0x4];
    /* 0x296 */ u8 drawDmgEffType;
    /* 0x297 */ char unk_297[0x5];
    /* 0x29C */ s16 timer; // mm's union of nextCutsceneType and timer
    /* 0x29E */ s16 targetRotY;
    /* 0x2A0 */ s16 baseRotY;
    /* 0x2A2 */ char unk_2A2[0x4];
    /* 0x2A6 */ s16 frontHalfRotZ;
    /* 0x2A8 */ s16 chargeUpTimer;
    /* 0x2AA */ char unk_2AA[0x2];
    /* 0x2AC */ s16 subCamId;
    /* 0x2AE */ char unk_2AE[0x6];
    /* 0x2B4 */ s32 direction; // See GohtDirection
    /* 0x2B8 */ char unk_2B8[0x4];
    /* 0x2BC */ f32 distToRightWall;
    /* 0x2C0 */ f32 distToLeftWall;
    /* 0x2C4 */ char unk_2C4[0x4];
    /* 0x2C8 */ f32 chargingLightOrbScale;
    /* 0x2CC */ f32 chargingLightningTranslateZ;
    /* 0x2D0 */ char unk_2D0[0xC];
    /* 0x2DC */ f32 drawDmgEffScale;
    /* 0x2E0 */ f32 drawDmgEffFrozenSteamScale;
    /* 0x2E4 */ f32 drawDmgEffAlpha;
    /* 0x2E8 */ char unk_2E8[0xBC8];
    /* 0xEB0 */ Vec3s headRot; // mm's at 0x374
    /* 0xEB6 */ Vec3s subCamRot;
    /* 0xEBC */ char unk_EBC[0xC];
    /* 0xEC8 */ Vec3f subCamEye;
    /* 0xED4 */ char unk_ED4[0xC0];
    /* 0xF94 */ Vec3f transformedPlayerPos; // mm's at 0x44C
    /* 0xFA0 */ char unk_FA0[0x34];
    /* 0xFD4 */ ColliderJntSph bodyCollider;
    /* 0xFF4 */ char unk_FF4[0x640];
    /* 0x1634 */ ColliderCylinder iceCollider; // mm's at 0x964
    /* 0x168C */ Actor* boulders[8];
    /* 0x16AC */ Actor* stalactites[20];                                               // mm's 10
    /* 0x16FC */ GohtRockEffect rockEffects[GOHT_ROCK_EFFECT_COUNT];                   // mm's at 0x9F8
    /* 0x27DC */ GohtLightningSegment lightningSegments[GOHT_LIGHTNING_SEGMENT_COUNT]; // mm's at 0x2618
    /* 0x331C */ GohtMalfunctionEffect malfunctionEffects[GOHT_MALFUNCTION_NUM_TYPES]
                                                         [GOHT_MALFUNCTION_EFFECTS_PER_TYPE];
    /* 0x38F8 */ char unk_38F8[0x98];
    /* 0x3990 */ u8 unk_3990; // MM3D's: bit 3 lets Goht drop a stalactite (mm's test is health < 20)
} BossHakugin;                // size = 0x3994 (at least)

#define GOHT_ANIM_STATIONARY ((struct AnimationHeader*)4) // mm's gGohtStationaryAnim, an index

// mm's GOHT_DMGEFF_*
#define GOHT_DMGEFF_FIRE 2
#define GOHT_DMGEFF_FREEZE 3
#define GOHT_DMGEFF_LIGHT_ORB 4
#define GOHT_DMGEFF_BLUE_LIGHT_ORB 13

void FUN_002c0f84(BossHakugin* self, PlayState* play);                                         // 0x2C0F84
void BossHakugin_FrozenBeforeFight(BossHakugin* self, PlayState* play);                        // 0x2C420C
void BossHakugin_CutsceneStart(BossHakugin* self, PlayState* play);                            // 0x3E71FC
void BossHakugin_SetupCutsceneStart(BossHakugin* self);                                        // 0x4AE76C
void BossHakugin_Throw(BossHakugin* self, PlayState* play);                                    // 0x24E448
void BossHakugin_ShootLightning(BossHakugin* self, PlayState* play);                           // 0x2A93D0
void BossHakugin_SetupRun(BossHakugin* self);                                                  // 0x2C7784
void BossHakugin_Wait(BossHakugin* self, PlayState* play);                                     // 0x3E9E04
void BossHakugin_SetupWait(BossHakugin* self, PlayState* play);                                // 0x4AF59C
void BossHakugin_SpawnSteam(BossHakugin* self, PlayState* play, s32 steamFollowsMeltingIce);   // 0x4DE728
void BossHakugin_UpdateSubCam(BossHakugin* self, PlayState* play, f32 posStep, s16 angleStep); // 0x4ED1E8
// MM3D adds arg3: it returns early when angleStep is under arg3 degrees (mm's DEG_TO_RAD(1)).
void BossHakugin_StepVector(Vec3f* norm, Vec3f* targetNorm, f32 angleStep, f32 arg3); // 0x520524

// MM3D only: called by EnHakurock_AddRockEffect with its new effect and the two arguments MM3D adds to it.
void FUN_00513d28(BossHakugin* parent, GohtRockEffect* rockEffect, s32 arg2, s32 arg3); // 0x513D28

static inline s32 BossHakugin_Vec3fNormalize(Vec3f* vec) {
    f32 magnitude = Math3D_Vec3fMagnitude(vec);

    if (magnitude < 0.0001f) {
        return false;
    }

    Math_Vec3f_Scale(vec, 1.0f / magnitude);
    return true;
}

#ifdef __cplusplus
}
#endif

#endif
