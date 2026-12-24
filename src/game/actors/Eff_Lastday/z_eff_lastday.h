// The fire wall of the moon crash cutscene. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Eff_Lastday/z_eff_lastday.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EFF_LASTDAY_H
#define MM3D_Z_EFF_LASTDAY_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct EffLastday {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ void* model; // MM3D's
    /* 0x1FC */ char unk_1FC[0xC];
} EffLastday; // size = 0x208

void FUN_0041f83c(Actor* thisx, PlayState* play); // 0x41F83C, mm's EffLastday_Destroy

#ifdef __cplusplus
}
#endif

#endif
