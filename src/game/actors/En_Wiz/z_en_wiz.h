// The Wizrobe. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Wiz/z_en_wiz.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_WIZ_H
#define MM3D_Z_EN_WIZ_H

#include "global.h"
#include "unk_17f1f4.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnWiz;

typedef void (*EnWizActionFunc)(struct EnWiz*, PlayState*);

typedef struct EnWiz {
    /* 0x0000 */ Actor actor;
    /* 0x01F8 */ SkelAnime skelAnime;
    /* 0x0284 */ char unk_284[0x7B8];
    /* 0x0A3C */ SkelAnime ghostSkelAnime[10]; // MM3D's
    /* 0x0FB4 */ char unk_FB4[0xB48];
    /* 0x1AFC */ Unk1D7194* ghostModels[10]; // MM3D's
    /* 0x1B24 */ void* unk_1B24;             // MM3D's: a model FUN_004d196c frees
    /* 0x1B28 */ void* unk_1B28;             // likewise
    /* 0x1B2C */ char unk_1B2C[0x4];
    /* 0x1B30 */ EnWizActionFunc actionFunc;
    /* 0x1B34 */ s16 action;
    /* 0x1B36 */ s16 timer;
    /* 0x1B38 */ s16 introCutsceneTimer;
    /* 0x1B3A */ s16 fightState;
    /* 0x1B3C */ char unk_1B3C[0x2];
    /* 0x1B3E */ s16 hasActiveProjectile;
    /* 0x1B40 */ s16 hasRunToEveryPlatform;
    /* 0x1B42 */ char unk_1B42[0x2];
    /* 0x1B44 */ s16 angularVelocity;
    /* 0x1B46 */ s16 alpha;
    /* 0x1B48 */ s16 platformLightAlpha;
    /* 0x1B4A */ s16 targetPlatformLightAlpha;
    /* 0x1B4C */ s16 introCutsceneCameraAngle; // mm's; MM3D also places the sub camera's eye by it
    /* 0x1B4E */ u8 shouldStartTimer;
    /* 0x1B4F */ u8 introCutsceneState;
    /* 0x1B50 */ char unk_1B50[0x4];
    /* 0x1B54 */ f32 animEndFrame;
    /* 0x1B58 */ f32 scale;
    /* 0x1B5C */ Vec3f staffFlamePos;
    /* 0x1B68 */ char unk_1B68[0xC];
    /* 0x1B74 */ Vec3f staffTargetFlameScale;
    /* 0x1B80 */ char unk_1B80[0x18];
    /* 0x1B98 */ Vec3f platformLightPos;
    /* 0x1BA4 */ Actor* platforms[10];
    /* 0x1BCC */ char unk_1BCC[0x4];
    /* 0x1BD0 */ s16 animLoopCounter;
    /* 0x1BD2 */ char unk_1BD2[0x6];
    /* 0x1BD8 */ ColliderJntSph ghostColliders;
    /* 0x1BF8 */ char unk_1BF8[0x320];
    /* 0x1F18 */ ColliderCylinder collider;
    /* 0x1F70 */ s32 platformCount;
    /* 0x1F74 */ s32 nextPlatformIndex;
    /* 0x1F78 */ char unk_1F78[0x2];
    /* 0x1F7A */ s16 type;
    /* 0x1F7C */ s16 switchFlag;
    /* 0x1F7E */ s16 subCamId;
    /* 0x1F80 */ char unk_1F80[0x10];
    /* 0x1F90 */ Vec3f bodyPartsPos[12];
    /* 0x2020 */ s16 bodyPartIndex;
    /* 0x2022 */ s16 ghostAlpha[10];
    /* 0x2036 */ s16 ghostNextPlatformIndex[10];
    /* 0x204A */ char unk_204A[0x2];
    /* 0x204C */ Vec3f ghostPos[10];
    /* 0x20C4 */ Vec3s ghostRot[10];
} EnWiz;

#define EN_WIZ_FIGHT_STATE_FIRST_PHASE 0
#define EN_WIZ_FIGHT_STATE_SECOND_PHASE_GHOSTS_COPY_WIZROBE 2
#define EN_WIZ_ACTION_DAMAGED 4
#define EN_WIZ_ACTION_BURST_INTO_FLAMES 6
#define EN_WIZ_ACTION_DISAPPEAR 3
#define EN_WIZ_ANIM_IDLE 0
#define NA_SE_EN_WIZ_UNARI 0x100050C
#define NA_SE_EN_WIZ_VOICE 0x100050E // mm's NA_SE_EN_WIZ_VOICE - SFX_FLAG
#define EN_WIZ_ACTION_APPEAR 1
#define EN_WIZ_INTRO_CS_NOT_STARTED 0
#define EN_WIZ_INTRO_CS_DISAPPEAR 6
#define EN_WIZ_INTRO_CS_END 7
#define EN_WIZ_ANIM_WIND_UP 3
#define EN_WIZ_ANIM_ATTACK 4
#define EN_WIZ_ANIM_DANCE 2
#define EN_WIZ_ACTION_RUN_BETWEEN_PLATFORMS 2
#define EN_WIZ_ACTION_ATTACK 8

#define NA_SE_EN_WIZ_RUN 0x100050D    // SFX_FLAG folded in
#define NA_SE_EN_WIZ_ATTACK 0x1000510 // SFX_FLAG folded in
#define NA_SE_PL_MAGIC_FIRE 0x100007A // SFX_FLAG folded in
#define EN_WIZ_TYPE_FIRE 0
#define EN_WIZ_TYPE_FIRE_NO_BGM 2
#define ACTOR_EN_WIZ_FIRE 0xFA // mm's 0x15F

void EnWiz_Destroy(Actor* thisx, PlayState* play);                      // 0x32B308
void EnWiz_Disappear(EnWiz* self, PlayState* play);                     // 0x554448
void EnWiz_Dance(EnWiz* self, PlayState* play);                         // 0x56BE54
void EnWiz_ChangeAnim(EnWiz* self, s32 animIndex, s32 updateGhostAnim); // 0x2F6428
void EnWiz_MoveGhosts(EnWiz* self);                                     // 0x37F364
void EnWiz_WindUp(EnWiz* self, PlayState* play);                        // 0x379FB4
void EnWiz_SetupDisappear(EnWiz* self);                                 // 0x2FABC8
void EnWiz_Attack(EnWiz* self, PlayState* play);                        // 0x271848
void EnWiz_SelectPlatform(EnWiz* self, PlayState* play);                // 0x289FD4
void EnWiz_Dead(EnWiz* self, PlayState* play);                          // 0x54E614
void EnWiz_Appear(EnWiz* self, PlayState* play);                        // 0x25326C
void EnWiz_StartIntroCutscene(EnWiz* self, PlayState* play);            // 0x46D14C
void EnWiz_SetupAppear(EnWiz* self, PlayState* play);                   // 0x33E12C
void EnWiz_SetupSecondPhaseCutscene(EnWiz* self, PlayState* play);      // 0x30DABC
void FUN_00575290(EnWiz* self, PlayState* play);                        // 0x575290, mm's EnWiz_SecondPhaseCutscene

#ifdef __cplusplus
}
#endif

#endif
