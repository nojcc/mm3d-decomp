// Items lying in the world, such as the Hero’s Bow. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Item_Etcetera/z_item_etcetera.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_ITEM_ETCETERA_H
#define MM3D_Z_ITEM_ETCETERA_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct ItemEtcetera;

typedef void (*ItemEtceteraActionFunc)(struct ItemEtcetera*, PlayState*);

typedef struct ItemEtcetera {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x6];
    /* 0x1FE */ s16 getItemId;
    /* 0x200 */ char unk_200[0x8];
    /* 0x208 */ ItemEtceteraActionFunc actionFunc;
    /* 0x20C */ void* model; // MM3D's
} ItemEtcetera;              // size = 0x210

#define ITEMETCETERA_GET_TREASUREFLAG(thisx) (((thisx)->params >> 8) & 0x1F)

void FUN_0048e6d0(Actor* thisx, PlayState* play); // 0x48E6D0, mm's ItemEtcetera_Destroy
void FUN_004c3370(Actor* thisx, PlayState* play); // 0x4C3370, mm's ItemEtcetera_Update

#ifdef __cplusplus
}
#endif

#endif
