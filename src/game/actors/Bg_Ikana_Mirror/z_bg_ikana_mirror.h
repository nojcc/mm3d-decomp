// The Stone Tower Temple's mirror. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Bg_Ikana_Mirror/z_bg_ikana_mirror.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_BG_IKANA_MIRROR_H
#define MM3D_Z_BG_IKANA_MIRROR_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct BgIkanaMirror;

typedef void (*BgIkanaMirrorActionFunc)(struct BgIkanaMirror*, PlayState*);

typedef struct BgIkanaMirror {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ ColliderTris mirrorCollider;
    /* 0x22C */ ColliderTrisElement mirrorColliderElements[9];
    /* 0x568 */ ColliderQuad lightRaysColliders[2];
    /* 0x668 */ BgIkanaMirrorActionFunc actionFunc;
    /* 0x66C */ char unk_66C[0x1C];
} BgIkanaMirror; // size = 0x688

void FUN_004d5fd8(Actor* thisx, PlayState* play); // 0x4D5FD8, mm's BgIkanaMirror_Update

#ifdef __cplusplus
}
#endif

#endif
