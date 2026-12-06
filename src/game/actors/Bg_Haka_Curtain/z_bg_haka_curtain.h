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
} BgHakaCurtain;

void func_80B6DD00(BgHakaCurtain* self, PlayState* play); // 0x340C0C

#ifdef __cplusplus
}
#endif

#endif
