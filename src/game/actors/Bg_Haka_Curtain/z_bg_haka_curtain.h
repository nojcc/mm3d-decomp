// The curtain in the Ikana Graveyard’s grave. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Bg_Haka_Curtain/z_bg_haka_curtain.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_BG_HAKA_CURTAIN_H
#define MM3D_Z_BG_HAKA_CURTAIN_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct BgHakaCurtain;

typedef void (*BgHakaCurtainActionFunc)(struct BgHakaCurtain*, PlayState*);

typedef struct BgHakaCurtain {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ BgHakaCurtainActionFunc actionFunc;
    /* 0x210 */ void* model; // func_003B9C2C's
} BgHakaCurtain;

void BgHakaCurtain_Init(Actor* thisx, PlayState* play);   // 0x4B2C74
void func_80B6DCAC(BgHakaCurtain* self, PlayState* play); // 0x58DAF8
void FUN_00583480(BgHakaCurtain* self, PlayState* play);  // 0x583480
void FUN_00340c0c(BgHakaCurtain* self, PlayState* play);  // 0x340C0C, mm's func_80B6DD00
void func_80B6DD5C(BgHakaCurtain* self, PlayState* play); // 0x30E9E0
void func_80B6DD9C(BgHakaCurtain* self, PlayState* play); // 0x523428
void BgHakaCurtain_Update(Actor* thisx, PlayState* play); // 0x4D4BB4

#ifdef __cplusplus
}
#endif

#endif
