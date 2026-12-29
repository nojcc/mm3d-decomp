// The Big Poe actor. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Bigpo/z_en_bigpo.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_BIGPO_H
#define MM3D_Z_EN_BIGPO_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnBigpo;

typedef void (*EnBigpoActionFunc)(struct EnBigpo*, PlayState*);

typedef enum EnBigpoType {
    /* 2 */ BIG_POE_TYPE_POSSIBLE_FIRE = 2,
    /* 3 */ BIG_POE_TYPE_CHOSEN_FIRE = 3,
    /* 4 */ BIG_POE_TYPE_REVEALED_FIRE = 4,
    /* 5 */ BIG_POE_TYPE_UNK5 = 5
} EnBigpoType;

#define EN_BIGPO_ANIM_FLOAT ((struct AnimationHeader*)3) // mm's gBigPoeFloatAnim, an index
#define EN_BIGPO_ANIM_AWAKEN_STRETCH 5                   // mm's gBigPoeAwakenStretchAnim, an index

#define NA_SE_EN_STALKIDS_APPEAR 0x10004DB
#define NA_SE_EN_PO_FLY 0x10004D9           // SFX_FLAG folded in
#define EN_BIGPO_SFX_FIRES_GATHER 0x1000769 // MM3D's, as the fires start circling (stage 3); mm plays none there
#define EN_BIGPO_SFX_WELL_APPEAR 0x10004E0  // MM3D's, as the well poe queues its cutscene; mm plays none

// A step scaled from mm's 20 frames a second to MM3D's 30, rounded half away from zero.
#define STEP_30FPS(x) (((x) > 0) ? (s32)((x) * 2.0f / 3.0f + 0.5f) : (s32)((x) * 2.0f / 3.0f - 0.5f))

typedef struct EnBigpoFireEffect {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ char unk_0C[0x4]; // mm's light
    /* 0x10 */ LightInfo info;
} EnBigpoFireEffect; // size = 0x28

typedef struct EnBigpo {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x14];
    /* 0x298 */ Color_RGBA8 mainColor;
    /* 0x29C */ char unk_29C[0x530];
    /* 0x7CC */ EnBigpoActionFunc actionFunc;
    /* 0x7D0 */ u8 storePrevBgm;
    /* 0x7D1 */ char unk_7D1[0x1];
    /* 0x7D2 */ s16 idleTimer;
    /* 0x7D4 */ s16 unk208;
    /* 0x7D6 */ s16 angularVelocity;
    /* 0x7D8 */ s16 unk20C;
    /* 0x7DA */ s16 subCamId;
    /* 0x7DC */ s16 switchFlag;
    /* 0x7DE */ s16 hoverHeightCycleTimer;
    /* 0x7E0 */ f32 fireRadius; // distance from center during conjunction cutscene
    /* 0x7E4 */ f32 savedHeight;
    /* 0x7E8 */ f32 drawDmgEffAlpha;
    /* 0x7EC */ f32 drawDmgEffScale;
    /* 0x7F0 */ Vec3f bodyPartsPos[12]; // mm has 9
    /* 0x880 */ Color_RGBA8 drawColor;  // mm's mainColor, as DrawMainBigpo draws it (AdjustPoAlpha's is at 0x298)
    /* 0x884 */ char unk_884[0x20];
    /* 0x8A4 */ ColliderCylinder collider;
    /* 0x8FC */ MtxF drawMtxF;
    /* 0x92C */ char unk_92C[0x8];
    /* 0x934 */ void** fireModels[3]; // MM3D's: each points at a fire's model
    /* 0x940 */ EnBigpoFireEffect fires[3];
} EnBigpo;

void EnBigpo_RevealedFire(Actor* thisx, PlayState* play);         // 0x500F4C
void EnBigpo_RevealedFireGrowing(EnBigpo* self, PlayState* play); // 0x4AEF04

void EnBigpo_SetupIdleFlying(EnBigpo* self);                       // 0x2C2EF8
void EnBigpo_IdleFlying(EnBigpo* self, PlayState* play);           // 0x53B8C8
void EnBigpo_SpinningUp(EnBigpo* self, PlayState* play);           // 0x3BAC3C
void EnBigpo_SpinAttack(EnBigpo* self, PlayState* play);           // 0x271E98
void EnBigpo_SpinningDown(EnBigpo* self, PlayState* play);         // 0x334D88
void EnBigpo_WarpingOut(EnBigpo* self, PlayState* play);           // 0x2FA160
void EnBigpo_BurnAwayDeath(EnBigpo* self, PlayState* play);        // 0x54ECA0
void EnBigpo_ScoopSoulIdle(EnBigpo* self, PlayState* play);        // 0x56442C
void EnBigpo_ScoopSoulAppearing(EnBigpo* self, PlayState* play);   // 0x37FF38
void EnBigpo_ScoopSoulFadingAway(EnBigpo* self, PlayState* play);  // 0x38003C
void EnBigpo_CheckHealth(EnBigpo* self, PlayState* play);          // 0x2786B8
void EnBigpo_RevealedFireIdle(EnBigpo* self, PlayState* play);     // 0x4EEC94
void EnBigpo_WaitingForDampe(EnBigpo* self, PlayState* play);      // 0x46D0C0
void EnBigpo_WaitCutsceneQueue(EnBigpo* self, PlayState* play);    // 0x3E620C
void EnBigpo_WellWaitForProximity(EnBigpo* self, PlayState* play); // 0x2FBE74
void EnBigpo_DrawMainBigpo(Actor* thisx, PlayState* play);         // 0x3F62AC
void EnBigpo_WarpingIn(EnBigpo* self, PlayState* play);            // 0x26FFA4
void EnBigpo_UpdateFire(Actor* thisx, PlayState* play);            // 0x500FD4
void EnBigpo_Die(EnBigpo* self, PlayState* play);                  // 0x4AEF8C
void EnBigpo_SpawnCutsceneStage2(EnBigpo* self, PlayState* play);  // 0x37CD40
void EnBigpo_SpawnCutsceneStage4(EnBigpo* self, PlayState* play);  // 0x2FBC6C
void EnBigpo_SpawnCutsceneStage6(EnBigpo* self, PlayState* play);  // 0x3BD1F8
void EnBigpo_SpawnCutsceneStage8(EnBigpo* self, PlayState* play);  // 0x490DFC
void EnBigpo_DrawCircleFlames(Actor* thisx, PlayState* play);      // 0x4B669C

void FUN_004e1ed0(Actor* thisx, PlayState* play); // 0x4E1ED0
void FUN_003b7dcc(void* arg0, s32 limbIndex, MtxF* mtx, Actor* thisx);
u32 FUN_003b7dc4(void);

#ifdef __cplusplus
}
#endif

#endif
