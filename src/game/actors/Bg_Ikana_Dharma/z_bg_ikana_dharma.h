// The punchable stone totem pieces of the Ikana Castle. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Bg_Ikana_Dharma/z_bg_ikana_dharma.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_BG_IKANA_DHARMA_H
#define MM3D_Z_BG_IKANA_DHARMA_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct BgIkanaDharma;

typedef void (*BgIkanaDharmaActionFunc)(struct BgIkanaDharma*, PlayState*);

typedef struct BgIkanaDharma {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ ColliderCylinder collider;
    /* 0x264 */ BgIkanaDharmaActionFunc actionFunc;
    /* 0x268 */ s8 cutsceneFramesRemaining;
    /* 0x269 */ char unk_269[0x3];
    /* 0x26C */ void* model;
    /* 0x270 */ u8 unk_270; // MM3D's: set, the last piece sets switch flag 35 as it vanishes
} BgIkanaDharma;

#define BGIKANADHARMA_GET_SWITCH_FLAG(thisx) ((((thisx)->params) >> 8) & 0x7F)
#define NA_SE_EV_DARUMA_VANISH 0x1000413

void BgIkanaDharma_WaitForCutsceneToEnd(BgIkanaDharma* self, PlayState* play); // 0x284310
void BgIkanaDharma_WaitForHit(BgIkanaDharma* self, PlayState* play);           // 0x583484
void BgIkanaDharma_StartCutscene(BgIkanaDharma* self, PlayState* play);        // 0x340C50
void BgIkanaDharma_Update(Actor* thisx, PlayState* play);                      // 0x4D5BCC
void BgIkanaDharma_Destroy(Actor* thisx, PlayState* play);                     // 0x4B3308

extern ColliderCylinderInit D_0065D394; // 0x0065D394, mm's sCylinderInit
extern InitChainEntry D_0065D3CC[];     // 0x0065D3CC, mm's sInitChain

#define BGIKANADHARMA_IS_CHILD(thisx) (((thisx)->params >> 5) & 1)
#define BGIKANADHARMA_NUM_SEGMENTS(thisx) ((thisx)->params & 0xF)
#define BGIKANADHARMA_PARAMS(switchFlag, isChild, numSegments) \
    (((switchFlag & 0x7F) << 8) | ((isChild & 1) << 5) | (numSegments & 0xF))

#ifdef __cplusplus
}
#endif

#endif
