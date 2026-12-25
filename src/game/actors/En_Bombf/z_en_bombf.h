// The Bomb Flower. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Bombf/z_en_bombf.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_BOMBF_H
#define MM3D_Z_EN_BOMBF_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnBombf;

typedef void (*EnBombfActionFunc)(struct EnBombf*, PlayState*);

#define ENBOMBF_GET(thisx) ((thisx)->params)

#define ENBOMBF_0 0
#define ENBOMBF_1 1

typedef struct EnBombf {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ColliderCylinder colliderCylinder;
    /* 0x250 */ ColliderJntSph colliderJntSph;
    /* 0x270 */ ColliderJntSphElement colliderJntSphElements[1];
    /* 0x2C0 */ s16 timer;
    /* 0x2C4 */ EnBombfActionFunc actionFunc;
    /* 0x2C8 */ s32 unk_1F8;
    /* 0x2CC */ u8 unk_1FC;
    /* 0x2CE */ s16 unk_1FE;
    /* 0x2D0 */ f32 unk_200;
    /* 0x2D4 */ f32 unk_204;
    /* 0x2D8 */ void* models[3]; // MM3D's: func_003B9C2C's
} EnBombf;

extern ColliderCylinderInit sEnBombfCylinderInit; // 0x006718D4, mm's sCylinderInit
extern ColliderJntSphInit sEnBombfJntSphInit;     // 0x0067190C, mm's sJntSphInit

void EnBombf_Init(Actor* thisx, PlayState* play);   // 0x3AE510
void func_808AEAE0(EnBombf* self, PlayState* play); // 0x4EAFAC
void func_808AEE3C(EnBombf* self, PlayState* play); // 0x2F14D4

#ifdef __cplusplus
}
#endif

#endif
