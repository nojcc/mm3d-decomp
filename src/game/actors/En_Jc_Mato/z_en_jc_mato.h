// The boat cruise's target. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Jc_Mato/z_en_jc_mato.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_JC_MATO_H
#define MM3D_Z_EN_JC_MATO_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnJcMato;

typedef void (*EnJcMatoActionFunc)(struct EnJcMato*, PlayState*);

typedef struct EnJcMato {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ EnJcMatoActionFunc actionFunc;
    /* 0x1FC */ ColliderSphere collider;
    /* 0x264 */ s16 despawnTimer;
    /* 0x266 */ s16 hitFlag;
    /* 0x268 */ Vec3f pos;
    /* 0x274 */ void* model;     // MM3D's: func_003B9C2C's
    /* 0x278 */ Actor* hitActor; // MM3D's
} EnJcMato;

void EnJcMato_Init(Actor* thisx, PlayState* play);   // 0x3FC808
void FUN_003fc8c0(Actor* thisx, PlayState* play);    // 0x3FC8C0, mm's EnJcMato_Destroy
void EnJcMato_Draw(Actor* thisx, PlayState* play);   // 0x45A34C
void EnJcMato_Idle(EnJcMato* self, PlayState* play); // 0x2E0884

#ifdef __cplusplus
}
#endif

#endif
