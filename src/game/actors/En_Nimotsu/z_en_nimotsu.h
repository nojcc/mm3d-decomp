// The bomb shop bag Sakon steals. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Nimotsu/z_en_nimotsu.h. The actor is 0x1F8, so the collider sits at 0x23C.
#ifndef MM3D_Z_EN_NIMOTSU_H
#define MM3D_Z_EN_NIMOTSU_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct EnNimotsu {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x44];
    /* 0x23C */ ColliderCylinder collider;
    /* 0x294 */ u16 dustDone;
    /* 0x296 */ s16 timer;
    /* 0x298 */ void* model; // MM3D's: FUN_001f4fec builds it
} EnNimotsu;

void EnNimotsu_Init(Actor* thisx, PlayState* play);   // 0x3FEC0C
void EnNimotsu_Update(Actor* thisx, PlayState* play); // 0x45C434

#ifdef __cplusplus
}
#endif

#endif
