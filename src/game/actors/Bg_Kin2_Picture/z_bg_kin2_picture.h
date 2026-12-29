// The Skull Kid painting in the Oceanside Spider House. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Bg_Kin2_Picture/z_bg_kin2_picture.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_BG_KIN2_PICTURE_H
#define MM3D_Z_BG_KIN2_PICTURE_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct BgKin2Picture;

typedef void (*BgKin2PictureActionFunc)(struct BgKin2Picture*, PlayState*);

#define BG_KIN2_PICTURE_SKULLTULA_COLLECTED(thisx) (((thisx)->params >> 5) & 1)
// MM3D's takes bits 2 to 7 (mm's ((u8)(((thisx & 0x3FC)) >> 2)) keeps bits 8 and 9 too).
#define BG_KIN2_PICTURE_GET_3FC(thisx) (((thisx) & 0xFC) >> 2)
#define BG_KIN2_PICTURE_SKULLTULA_SPAWN_PARAM(thisx) ((((thisx)->params & 0x1F) << 2) | 0xFF03)

typedef struct BgKin2Picture {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ ColliderTris colliderTris;
    /* 0x22C */ ColliderTrisElement colliderElement[2];
    /* 0x2E4 */ BgKin2PictureActionFunc actionFunc;
    /* 0x2E8 */ s16 step;
    /* 0x2EA */ s8 paintingTimer;
    /* 0x2EB */ s8 landTimer;
    /* 0x2EC */ s16 xOffsetAngle;
    /* 0x2EE */ s16 yOffsetAngle;
    /* 0x2F0 */ s8 cutsceneStarted;
    /* 0x2F1 */ s8 hasSpawnedDust;
    /* 0x2F2 */ s8 skulltulaNoiseTimer;
    /* 0x2F4 */ void* model; // MM3D's (func_003B9C2C)
} BgKin2Picture;

extern ColliderTrisInit sBgKin2PictureTrisInit;  // 0x0065DE14, mm's sTrisInit
extern InitChainEntry sBgKin2PictureInitChain[]; // 0x0065DE24, mm's sInitChain

void BgKin2Picture_Init(Actor* thisx, PlayState* play);                // 0x4B47B8
void BgKin2Picture_Wait(BgKin2Picture* self, PlayState* play);         // 0x381B94
void BgKin2Picture_PlayCutscene(BgKin2Picture* self, PlayState* play); // 0x340C9C
void FUN_0025b5d0(BgKin2Picture* self, PlayState* play);               // 0x25B5D0, mm's BgKin2Picture_Shiver
void FUN_004d626c(Actor* thisx, PlayState* play);                      // 0x4D626C, mm's BgKin2Picture_Update

#ifdef __cplusplus
}
#endif

#endif
