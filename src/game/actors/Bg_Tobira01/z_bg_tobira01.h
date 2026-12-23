// The Goron Shrine's gate. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Bg_Tobira01/z_bg_tobira01.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_BG_TOBIRA01_H
#define MM3D_Z_BG_TOBIRA01_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct BgTobira01;

typedef void (*BgTobira01ActionFunc)(struct BgTobira01*, PlayState*);

typedef struct BgTobira01 {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ BgTobira01ActionFunc actionFunc;
    /* 0x210 */ s16 posYTick;
    /* 0x212 */ s16 timer;
    /* 0x214 */ f32 posY;
    /* 0x218 */ s32 cutsceneRequested;
    /* 0x21C */ s32 unk16C; // mm's name, after its offset there
    /* 0x220 */ void* model;
} BgTobira01;

void BgTobira01_Action(BgTobira01* self, PlayState* play); // 0x2BACDC

#ifdef __cplusplus
}
#endif

#endif
