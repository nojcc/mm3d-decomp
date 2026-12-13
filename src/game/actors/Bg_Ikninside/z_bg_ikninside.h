// Ikana Castle’s inside rooms. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Bg_Ikninside/z_bg_ikninside.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_BG_IKNINSIDE_H
#define MM3D_Z_BG_IKNINSIDE_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct BgIkninside;

typedef void (*BgIkninsideActionFunc)(struct BgIkninside*, PlayState*);

#define BG_IKNINSIDE_GET_SWITCH_FLAG(thisx) ((u16)(thisx)->params >> 9)

typedef struct BgIkninside {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ ColliderCylinder collider;
    /* 0x264 */ ColliderCylinder collider2;
    /* 0x2BC */ char unk_2BC[0x4];
    /* 0x2C0 */ BgIkninsideActionFunc actionFunc;
    /* 0x2C4 */ void* model;
    /* 0x2C8 */ u8 unk_2C8;
    /* 0x2C9 */ u8 unk_2C9;
    /* 0x2CA */ u8 csId;
} BgIkninside;

extern ColliderCylinderInit sBgIkninsideCylinderInit;  // 0x65D908
extern ColliderCylinderInit sBgIkninsideCylinderInit2; // 0x65D940

void BgIkninside_Init(Actor* thisx, PlayState* play);   // 0x44DBE0
void func_80C07220(BgIkninside* self, PlayState* play); // 0x581624
void func_80C072D0(BgIkninside* self, PlayState* play); // 0x58C90C

#ifdef __cplusplus
}
#endif

#endif
