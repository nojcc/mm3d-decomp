// The Skullwalltula. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Sw/z_en_sw.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_SW_H
#define MM3D_Z_EN_SW_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnSw;

typedef void (*EnSwActionFunc)(struct EnSw*, PlayState*);

// MM3D's offsets.
typedef struct EnSw {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ EnSwActionFunc actionFunc;
    /* 0x288 */ ColliderSphere collider;
} EnSw;

void FUN_002e86bc(Actor* thisx, PlayState* play); // 0x2E86BC, mm's EnSw_Destroy

#ifdef __cplusplus
}
#endif

#endif
