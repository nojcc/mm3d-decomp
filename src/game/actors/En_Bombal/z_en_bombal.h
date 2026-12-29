// The Majora balloon the Bombers pop. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Bombal/z_en_bombal.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_BOMBAL_H
#define MM3D_Z_EN_BOMBAL_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#define ACTOR_EN_BOMBAL 0x211

struct EnBombal;

typedef void (*EnBombalActionFunc)(struct EnBombal*, PlayState*);

typedef struct EnBombalEffect {
    /* 0x00 */ u8 isEnabled;
    /* 0x04 */ Vec3f pos;
    /* 0x10 */ char unk10[0x4]; // mm's name
    /* 0x14 */ s16 alpha;
    /* 0x16 */ s16 alphaFadeDelay;
    /* 0x18 */ Vec3f velocity;
    /* 0x24 */ Vec3f accel;
    /* 0x30 */ f32 scale;
} EnBombalEffect; // size = 0x34

typedef struct EnBombal {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ EnBombalActionFunc actionFunc;
    /* 0x1FC */ s16 timer;
    /* 0x1FE */ s16 isPopped;
    /* 0x200 */ s16 csId;
    /* 0x204 */ f32 scale;
    /* 0x208 */ f32 oscillationAngle;
    /* 0x20C */ ColliderCylinder collider;
    /* 0x264 */ EnBombalEffect effects[20]; // mm's 200
    /* 0x674 */ void* model;                // MM3D's: func_003B9C2C's
    /* 0x678 */ void* model2;               // MM3D's: func_003B9C2C's
    /* 0x67C */ void* effectModels[20];     // MM3D's: FUN_00203a30's
} EnBombal;                                 // size = 0x6CC

extern ColliderCylinderInit sEnBombalCylinderInit; // 0x006717B4, mm's sCylinderInit

void EnBombal_Init(Actor* thisx, PlayState* play);    // 0x3CBBFC
void EnBombal_Destroy(Actor* thisx, PlayState* play); // 0x3CBCE4
void func_80C05B3C(EnBombal* self, PlayState* play);  // 0x56D3D0

#ifdef __cplusplus
}
#endif

#endif
