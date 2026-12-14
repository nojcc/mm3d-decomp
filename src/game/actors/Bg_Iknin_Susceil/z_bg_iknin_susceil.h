// The falling ceiling in Ikana Castle. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Bg_Iknin_Susceil/z_bg_iknin_susceil.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_BG_IKNIN_SUSCEIL_H
#define MM3D_Z_BG_IKNIN_SUSCEIL_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#define SUSCEIL_GET_SWITCH_FLAG(thisx) (((thisx)->params) & 0x7F)

struct BgIkninSusceil;

typedef void (*BgIkninSusceilActionFunc)(struct BgIkninSusceil*, PlayState*);

typedef struct BgIkninSusceil {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ char unk_20C[0x4];
    /* 0x210 */ BgIkninSusceilActionFunc actionFunc;
} BgIkninSusceil;

void func_80C0ACE8(BgIkninSusceil* self, PlayState* play); // 0x3416A4
void func_80C0AD64(BgIkninSusceil* self, PlayState* play); // 0x2AB538

#ifdef __cplusplus
}
#endif

#endif
