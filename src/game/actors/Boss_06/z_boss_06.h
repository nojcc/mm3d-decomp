// Igos du Ikana's throne-room curtains. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Boss_06/z_boss_06.h, as far as the functions in this directory read it. MM3D keeps the
// curtain's texture out of the actor, so maxStepScale is at 0x3BC.
#ifndef MM3D_Z_BOSS_06_H
#define MM3D_Z_BOSS_06_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct Boss06;

typedef void (*Boss06ActionFunc)(struct Boss06*, PlayState*);

#define ENBOSS06_GET_PARAMS(thisx) ((thisx)->params)

#define BOSS06_DRAWFLAG_CURTAIN (1 << 0)

typedef struct Boss06 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ u8 drawFlags;
    /* 0x1F9 */ char unk_1F9[0x7];
    /* 0x200 */ ColliderCylinder collider;
    /* 0x258 */ Boss06ActionFunc actionFunc;
    /* 0x25C */ f32 lightRayBrightness;
    /* 0x260 */ f32 lightRayTopVerticesOffset;
    /* 0x264 */ f32 lightRayBaseOffsetZ;
    /* 0x268 */ f32 curtainHeight;
    /* 0x26C */ f32 lensFlareYOffset;
    /* 0x270 */ Vec3f arrowHitPos;
    /* 0x27C */ Vec3f arrowHitPosScaled;
    /* 0x288 */ u8 unk_288;
    /* 0x289 */ u8 csState;
    /* 0x28A */ char unk_28A[0x12];
    /* 0x29C */ f32 lightOrbScale;
    /* 0x2A0 */ f32 lightOrbAlphaFactor;
    /* 0x2A4 */ f32 lensFlareScale;
    /* 0x2A8 */ char unk_2A8[0xC];
    /* 0x2B4 */ Model* models[16];              // MM3D's
    /* 0x2F4 */ void* unk_2F4;                  // MM3D's: a model of FUN_001f1398's manager
    /* 0x2F8 */ Model* unk_2F8;                 // MM3D's
    /* 0x2FC */ Model* unk_2FC;                 // MM3D's
    /* 0x300 */ Model* unk_300;                 // MM3D's
    /* 0x304 */ struct Unk63A554* limbCallback; // MM3D's
    /* 0x308 */ Vec3f unk_308;                  // MM3D's
    /* 0x314 */ char unk_314[0xA8];
    /* 0x3BC */ f32 maxStepScale;
} Boss06;

#define NA_SE_EV_CURTAIN_DOWN 0x10003E3 // SFX_FLAG folded in, as mm's NA_SE_EV_CURTAIN_DOWN - SFX_FLAG

#define BOSS06_CS_STATE_BEGIN 0
#define BOSS06_DMGEFF_FIRE_ARROW 2

extern DamageTable D_0065FFF4;          // mm's sDamageTable
extern ColliderCylinderInit D_00660014; // mm's sCylinderInit
extern Vec3f D_0066004C[];              // mm's sCurtainLocations
extern Vec3f D_00660064[];
extern f32 D_006886B8;
extern f32 D_006886BC;

void Boss06_CloseCurtain(Boss06* self, PlayState* play);           // 0x562CDC
void FUN_0030499c(Boss06* self, PlayState* play);                  // 0x30499C
void FUN_0037b01c(Boss06* self, PlayState* play);                  // 0x37B01C
void Boss06_CurtainClosed(Boss06* self, PlayState* play);          // 0x2768F0
void Boss06_CurtainBurningCutscene(Boss06* self, PlayState* play); // 0x37A920

#ifdef __cplusplus
}
#endif

#endif
