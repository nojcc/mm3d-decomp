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
    /* 0x66C */ char unk_66C[0x8];
    /* 0x674 */ s16 lightRayCharge;
    /* 0x676 */ u8 lightAbsorptionAlpha;
    /* 0x677 */ u8 lightEmissionAlpha;
    /* 0x678 */ char unk_678[0x4];
    /* 0x67C */ struct Model* unk_67C; // the mirror, as drawn by FUN_004d5d64
    /* 0x680 */ struct Model* unk_680; // the light it absorbs
    /* 0x684 */ struct Model* unk_684; // the light it emits
} BgIkanaMirror;                       // size = 0x688

void BgIkanaMirror_Wait(BgIkanaMirror* self, PlayState* play);      // 0x2AC6C8
void BgIkanaMirror_EmitLight(BgIkanaMirror* self, PlayState* play); // 0x3C0C08
void FUN_004d5d64(Actor* thisx, PlayState* play);                   // 0x4D5D64, mm's BgIkanaMirror_Draw
void FUN_004d5fd8(Actor* thisx, PlayState* play);                   // 0x4D5FD8, mm's BgIkanaMirror_Update

#ifdef __cplusplus
}
#endif

#endif
