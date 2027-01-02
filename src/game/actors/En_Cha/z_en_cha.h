// The hanging laundry. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Cha/z_en_cha.h, as far as EnCha_Update reads it.
#ifndef MM3D_Z_EN_CHA_H
#define MM3D_Z_EN_CHA_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnCha;

typedef void (*EnChaActionFunc)(struct EnCha*, PlayState*);

typedef struct EnCha {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ColliderCylinder collider;
    /* 0x250 */ EnChaActionFunc actionFunc;
    /* 0x254 */ struct Model* models[2]; // MM3D's: the two models EnCha_Draw draws
} EnCha;

void EnCha_Update(Actor* thisx, PlayState* play); // 0x394074
void EnCha_Draw(Actor* thisx, PlayState* play);   // 0x393F38
void EnCha_Idle(EnCha* self, PlayState* play);    // 0x58862C
void EnCha_Ring(EnCha* self, PlayState* play);    // 0x259C64

#ifdef __cplusplus
}
#endif

#endif
