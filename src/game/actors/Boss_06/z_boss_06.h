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
    /* 0x1F9 */ char unk_1F9[0x5F];
    /* 0x258 */ Boss06ActionFunc actionFunc;
    /* 0x25C */ f32 lightRayBrightness;
    /* 0x260 */ f32 lightRayTopVerticesOffset;
    /* 0x264 */ f32 lightRayBaseOffsetZ;
    /* 0x268 */ f32 curtainHeight;
    /* 0x26C */ f32 lensFlareYOffset;
    /* 0x270 */ char unk_270[0x30];
    /* 0x2A0 */ f32 lightOrbAlphaFactor;
    /* 0x2A4 */ f32 lensFlareScale;
    /* 0x2A8 */ char unk_2A8[0x114];
    /* 0x3BC */ f32 maxStepScale;
} Boss06;

#define NA_SE_EV_CURTAIN_DOWN 0x10003E3 // SFX_FLAG folded in, as mm's NA_SE_EV_CURTAIN_DOWN - SFX_FLAG

void Boss06_CloseCurtain(Boss06* self, PlayState* play);  // 0x562CDC
void Boss06_CurtainClosed(Boss06* self, PlayState* play); // 0x2768F0

#ifdef __cplusplus
}
#endif

#endif
