// The Southern Swamp tour boat. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Bg_Ingate/z_bg_ingate.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_BG_INGATE_H
#define MM3D_Z_BG_INGATE_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct BgIngate;

typedef void (*BgIngateActionFunc)(struct BgIngate*, PlayState*);

typedef struct BgIngate {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ BgIngateActionFunc actionFunc;
    /* 0x210 */ u16 unk160; // mm's name, after its offset there
} BgIngate;

void func_809543D4(BgIngate* self, PlayState* play); // 0x52DEA4

#ifdef __cplusplus
}
#endif

#endif
