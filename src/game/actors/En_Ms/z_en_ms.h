// The bean seller. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Ms/z_en_ms.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_MS_H
#define MM3D_Z_EN_MS_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnMs;

typedef void (*EnMsActionFunc)(struct EnMs*, PlayState*);

typedef struct EnMs {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x280 */ char unk_280[0x4E4];
    /* 0x764 */ EnMsActionFunc actionFunc;
    /* 0x768 */ ColliderCylinder collider;
} EnMs;

void EnMs_Talk(EnMs* self, PlayState* play);     // 0x2B9848
void EnMs_Wait(EnMs* self, PlayState* play);     // 0x29A2C0
void EnMs_Update(Actor* thisx, PlayState* play); // 0x362E30

#ifdef __cplusplus
}
#endif

#endif
