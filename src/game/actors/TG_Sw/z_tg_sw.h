// A tag for the Skullwalltulas (EnSw) whose params share its field. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_TG_Sw/z_tg_sw.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_TG_SW_H
#define MM3D_Z_TG_SW_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct TGSw;

typedef void (*TGSwActionFunc)(struct TGSw*, PlayState*);

typedef struct TGSw {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ TGSwActionFunc actionFunc;
} TGSw;

void TGSw_Die(TGSw* self, PlayState* play);  // 0x3DD3AC
void TGSw_Idle(TGSw* self, PlayState* play); // 0x246B38

#define TGSW_GET_FC(thisx) ((((thisx)->params & 0xFC) >> 2) & 0xFF)
// EnSw's same field of its params (mm's z_en_sw.h).
#define ENSW_GET_FC(thisx) ((((thisx)->params & 0xFC) >> 2) & 0xFF)

#ifdef __cplusplus
}
#endif

#endif
