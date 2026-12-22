// The Goron Shrine's Gorons and the Goron Village bomb shop's. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_S_Goro/z_en_s_goro.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_S_GORO_H
#define MM3D_Z_EN_S_GORO_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnSGoro;

typedef void (*EnSGoroActionFunc)(struct EnSGoro*, PlayState*);

typedef struct EnSGoro {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x284];
    /* 0x47C */ EnSGoroActionFunc actionFunc;
    /* 0x480 */ char unk_480[0x58];
    /* 0x4D8 */ u16 actionFlags;
    /* 0x4DA */ char unk_4DA[0x7FE];
    /* 0xCD8 */ u16 textId;
    /* 0xCDA */ char unk_CDA[0x6];
    /* 0xCE0 */ s16 powderKegPrice;
} EnSGoro;

#define EN_S_GORO_ACTIONFLAG_ENGAGED (1 << 4)
#define EN_S_GORO_ACTIONFLAG_LASTMESSAGE (1 << 5)

void EnSGoro_ShopGoron_Talk(EnSGoro* self, PlayState* play);         // 0x29ADF0
u16 EnSGoro_ShrineGoron_NextTextId(EnSGoro* self, PlayState* play);  // 0x4688F0
void EnSGoro_SpringShrineGoron_Idle(EnSGoro* self, PlayState* play); // 0x29B14C
void EnSGoro_WinterShrineGoron_Idle(EnSGoro* self, PlayState* play); // 0x26A0A0
void EnSGoro_ShopGoron_FinishTransaction(EnSGoro* self, PlayState* play);

#ifdef __cplusplus
}
#endif

#endif
