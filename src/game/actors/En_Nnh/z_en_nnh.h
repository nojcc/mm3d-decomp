// Butler's son, the Deku in the Swamp Spider House actor. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Nnh/z_en_nnh.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_NNH_H
#define MM3D_Z_EN_NNH_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnNnh;

typedef void (*EnNnhActionFunc)(struct EnNnh*, PlayState*);

typedef struct EnNnh {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ColliderCylinder collider;
    /* 0x250 */ EnNnhActionFunc actionFunc;
    /* 0x254 */ void* model;
} EnNnh; // size = 0x258

extern ColliderCylinderInit sEnNnhCylinderInit; // 0x0067F59C, mm's sCylinderInit

void EnNnh_Init(Actor* thisx, PlayState* play);           // 0x32623C
void EnNnh_WaitForDialogue(EnNnh* self, PlayState* play); // 0x3A1618
void EnNnh_SetupWaitForDialogue(EnNnh* self);             // 0x4804A4
void EnNnh_Dialogue(EnNnh* self, PlayState* play);        // 0x326304
void FUN_003262d8(Actor* thisx, PlayState* play);         // 0x3262D8, mm's EnNnh_Destroy

#ifdef __cplusplus
}
#endif

#endif
