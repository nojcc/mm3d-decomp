// The carpenters who watch the moon disappear and the Indigo-Go's in the ending. From zeldaret/mm (CC0-1.0), commit
// c632c7afa7c1, src/overlays/actors/ovl_En_Ending_Hero5/z_en_ending_hero5.h, as far as the functions in this directory
// read it.
#ifndef MM3D_Z_EN_ENDING_HERO5_H
#define MM3D_Z_EN_ENDING_HERO5_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct EnEndingHero5 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x82C];
} EnEndingHero5; // size = 0xAB0

void FUN_004b74f0(Actor* thisx, PlayState* play); // 0x4B74F0, mm's EnEndingHero5_Destroy

#ifdef __cplusplus
}
#endif

#endif
