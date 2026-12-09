// Blue Bubble. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Bb/z_en_bb.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_BB_H
#define MM3D_Z_EN_BB_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

// MM3D's offsets.
typedef struct EnBb {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x280 */ char unk_280[0x2E4];
    /* 0x564 */ s16 timer;
    /* 0x566 */ s16 attackWaitTimer; // Cannot start attacking the player if this is non-zero
    /* 0x568 */ s16 targetYRotation;
    /* 0x56A */ char unk_56A[0x9A];
    /* 0x604 */ ColliderSphere collider;
} EnBb;

void EnBb_SetupFlyIdle(EnBb* self);            // 0x30349C
void EnBb_Down(EnBb* self, PlayState* play);   // 0x24C52C
void EnBb_Revive(EnBb* self, PlayState* play); // 0x26FB50

#ifdef __cplusplus
}
#endif

#endif
