// A snow-covered tree. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Snowwd/z_en_snowwd.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_SNOWWD_H
#define MM3D_Z_EN_SNOWWD_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#define SNOWWD_GET_DROP_TABLE(thisx) (((thisx)->params & 0xF80) >> 7)
#define SNOWWD_DROPPED_COLLECTIBLE(thisx) ((thisx)->home.rot.z)

#define DROP_TABLE_SIZE 16 // mm's z_en_item00.h
#define NA_SE_IT_REFLECTION_WOOD 0x100021E

typedef struct EnSnowwd {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ColliderCylinder collider;
    /* 0x250 */ s16 timer;
    /* 0x254 */ void* model; // MM3D's
    /* 0x258 */ char unk_258[0x4];
} EnSnowwd; // size = 0x25C

void FUN_003d56a4(Actor* thisx, PlayState* play);    // 0x3D56A4, mm's EnSnowwd_Destroy
void EnSnowwd_Idle(EnSnowwd* self, PlayState* play); // 0x58BA10

#ifdef __cplusplus
}
#endif

#endif
