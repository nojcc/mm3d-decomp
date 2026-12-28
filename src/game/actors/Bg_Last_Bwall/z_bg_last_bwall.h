// A wall on the Moon that a bomb blast opens. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Bg_Last_Bwall/z_bg_last_bwall.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_BG_LAST_BWALL_H
#define MM3D_Z_BG_LAST_BWALL_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct BgLastBwall;

typedef void (*BgLastBwallActionFunc)(struct BgLastBwall*, PlayState*);

#define BGLASTBWALL_GET_SWITCH_FLAG(thisx) ((thisx)->params & 0x7F)

typedef struct BgLastBwall {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ BgLastBwallActionFunc actionFunc;
    /* 0x210 */ ColliderTris colliderTris;
    /* 0x230 */ char unk_230[0xBC];
    /* 0x2EC */ void* model; // MM3D's
} BgLastBwall;

void FUN_00582154(BgLastBwall* self, PlayState* play); // 0x582154, mm's func_80C187F8
void FUN_0044334c(BgLastBwall* self, PlayState* play); // 0x44334C, mm's func_80C18884
void FUN_00473f88(Actor* thisx, PlayState* play);      // 0x473F88, mm's BgLastBwall_Destroy

#ifdef __cplusplus
}
#endif

#endif
