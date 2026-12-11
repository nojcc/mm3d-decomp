// A Gold Skulltula's token. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Si/z_en_si.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_SI_H
#define MM3D_Z_EN_SI_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnSi;

typedef void (*EnSiActionFunc)(struct EnSi*, PlayState*);

typedef struct EnSi {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ EnSiActionFunc actionFunc;
    /* 0x1FC */ ColliderSphere collider;
    /* 0x264 */ void* unk_264; // FUN_00504ce8's first result
    /* 0x268 */ void* unk_268; // FUN_00504ce8's second result
} EnSi;

#define ENSI_GET_CHEST_FLAG(thisx) (((thisx)->params & 0xFC) >> 2)

#define SPIDER_HOUSE_TOKENS_REQUIRED 30

void EnSi_DraggedByHookshot(EnSi* self, PlayState* play); // 0x52A0CC
void EnSi_Init(Actor* thisx, PlayState* play);            // 0x2E7F14

extern ColliderSphereInit sEnSiSphereInit;          // 0x006832B4, mm's sSphereInit
extern CollisionCheckInfoInit2 sEnSiColChkInfoInit; // 0x006832EC; mm's sDamageTable follows it

#ifdef __cplusplus
}
#endif

#endif
