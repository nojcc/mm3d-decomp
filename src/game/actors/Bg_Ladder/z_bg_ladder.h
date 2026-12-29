// The wooden ladders that appear when a switch flag is set. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Bg_Ladder/z_bg_ladder.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_BG_LADDER_H
#define MM3D_Z_BG_LADDER_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct BgLadder;

typedef void (*BgLadderActionFn)(struct BgLadder*, PlayState*);

#define BGLADDER_GET_SIZE(thisx) ((thisx)->params & 0xFF)
#define BGLADDER_GET_SWITCH_FLAG(thisx) (((thisx)->params >> 8) & 0xFF)

typedef enum {
    /* 0 */ LADDER_SIZE_12RUNG,
    /* 1 */ LADDER_SIZE_16RUNG,
    /* 2 */ LADDER_SIZE_20RUNG,
    /* 3 */ LADDER_SIZE_24RUNG
} BgLadderSize;

typedef struct BgLadder {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ BgLadderActionFn action;
    /* 0x210 */ s16 alpha;
    /* 0x212 */ s16 switchFlag;
    /* 0x214 */ void* model; // MM3D's: the model func_003B9C2C makes
} BgLadder;

extern InitChainEntry sBgLadderInitChain[]; // 0x0065DEB4, mm's sInitChain
extern const Color_RGBAf D_00622084;        // white, clear: BgLadder_Draw sets its alpha

void BgLadder_Init(Actor* thisx, PlayState* play);            // 0x3C4248
void BgLadder_DoNothing(BgLadder* self, PlayState* play);     // 0x565448
void BgLadder_Wait(BgLadder* self, PlayState* play);          // 0x56D10C
void BgLadder_StartCutscene(BgLadder* self, PlayState* play); // 0x3E6A08
void BgLadder_FadeIn(BgLadder* self, PlayState* play);        // 0x2700D0
void BgLadder_Draw(Actor* thisx, PlayState* play);            // 0x41B2C8

#ifdef __cplusplus
}
#endif

#endif
