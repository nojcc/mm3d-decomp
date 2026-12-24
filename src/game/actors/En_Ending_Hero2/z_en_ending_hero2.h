// Viscen, who watches the moon disappear and the wedding in the ending. From zeldaret/mm (CC0-1.0), commit
// c632c7afa7c1, src/overlays/actors/ovl_En_Ending_Hero2/z_en_ending_hero2.h, as far as the functions in this directory
// read it.
#ifndef MM3D_Z_EN_ENDING_HERO2_H
#define MM3D_Z_EN_ENDING_HERO2_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct EnEndingHero2 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x688];
} EnEndingHero2; // size = 0x90C

void FUN_004b703c(Actor* thisx, PlayState* play); // 0x4B703C, mm's EnEndingHero2_Destroy

#ifdef __cplusplus
}
#endif

#endif
