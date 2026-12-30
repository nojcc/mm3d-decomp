// The falling ceiling in Ikana Castle. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Bg_Iknin_Susceil/z_bg_iknin_susceil.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_BG_IKNIN_SUSCEIL_H
#define MM3D_Z_BG_IKNIN_SUSCEIL_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#define SUSCEIL_GET_SWITCH_FLAG(thisx) (((thisx)->params) & 0x7F)
#define SUSCEIL_GET_TIMER(thisx) \
    (((thisx)->params >> 8) & 0xFF) // MM3D's: the frames the ceiling waits, at the top and after its fall (165 when 0)

struct BgIkninSusceil;

typedef void (*BgIkninSusceilActionFunc)(struct BgIkninSusceil*, PlayState*);

typedef struct BgIkninSusceil {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ char unk_20C[0x4];
    /* 0x210 */ BgIkninSusceilActionFunc actionFunc;
    /* 0x214 */ s16 timer;
    /* 0x216 */ char unk_216[0x6];
    /* 0x21C */ Model* model;
} BgIkninSusceil;

void func_80C0AB44(BgIkninSusceil* self, PlayState* play); // 0x5234F0
void func_80C0ACE8(BgIkninSusceil* self, PlayState* play); // 0x3416A4
void FUN_002598a8(BgIkninSusceil* self, PlayState* play);  // 0x2598A8
void FUN_002ad28c(BgIkninSusceil* self, PlayState* play);  // 0x2AD28C, mm's func_80C0ABA8
void func_80C0AD64(BgIkninSusceil* self, PlayState* play); // 0x2AB538
void FUN_003bed64(Actor* thisx);                           // 0x3BED64, mm's func_80C0AD44
void FUN_005780e4(BgIkninSusceil* self, PlayState* play);  // 0x5780E4

#ifdef __cplusplus
}
#endif

#endif
