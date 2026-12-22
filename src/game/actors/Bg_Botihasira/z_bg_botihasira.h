// The goal post of Beaver Race. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Bg_Botihasira/z_bg_botihasira.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_BG_BOTIHASIRA_H
#define MM3D_Z_BG_BOTIHASIRA_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct BgBotihasira;

typedef void (*BgBotihasiraActionFunc)(struct BgBotihasira*, PlayState*);

typedef struct BgBotihasira {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ BgBotihasiraActionFunc actionFunc;
    /* 0x210 */ ColliderCylinder collider;
    /* 0x268 */ void* model; // MM3D's
} BgBotihasira;

void BgBotihasira_Update(Actor* thisx, PlayState* play2); // 0x4B1778

#ifdef __cplusplus
}
#endif

#endif
