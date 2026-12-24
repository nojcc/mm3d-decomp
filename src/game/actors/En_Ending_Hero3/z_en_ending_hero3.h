// Mutoh, who watches the moon disappear and the wedding in the ending. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Ending_Hero3/z_en_ending_hero3.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_ENDING_HERO3_H
#define MM3D_Z_EN_ENDING_HERO3_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct EnEndingHero3 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x890];
} EnEndingHero3; // size = 0xB14

void FUN_004b7160(Actor* thisx, PlayState* play); // 0x4B7160, mm's EnEndingHero3_Destroy

#ifdef __cplusplus
}
#endif

#endif
