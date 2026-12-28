// Weather and ambience particles. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Object_Kankyo/z_object_kankyo.h, as far as the functions in this directory read it; MM3D's
// layout.
#ifndef MM3D_Z_OBJECT_KANKYO_H
#define MM3D_Z_OBJECT_KANKYO_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct ObjectKankyo;

typedef void (*ObjectKankyoActionFunc)(struct ObjectKankyo*, PlayState*);

typedef struct ObjectKankyo {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x80C];
    /* 0xA04 */ ObjectKankyoActionFunc actionFunc;
    /* 0xA08 */ void* unk_A08;    // MM3D's: freed with FUN_0020b8b8 for params 1 to 4
    /* 0xA0C */ void* unk_A0C;    // MM3D's: freed with FUN_0020b8b8 for params 0
    /* 0xA10 */ void* models[30]; // MM3D's: freed with func_0048E654 for params 0
} ObjectKankyo;                   // size = 0xA88, the profile's

void ObjectKankyo_Destroy(Actor* thisx, PlayState* play); // 0x489ACC
void FUN_004c0a84(Actor* thisx, PlayState* play);         // 0x4C0A84, mm's ObjectKankyo_Update

#ifdef __cplusplus
}
#endif

#endif
