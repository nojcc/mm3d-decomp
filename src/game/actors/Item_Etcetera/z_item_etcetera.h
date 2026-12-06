// Items lying in the world, such as the Hero’s Bow. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Item_Etcetera/z_item_etcetera.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_ITEM_ETCETERA_H
#define MM3D_Z_ITEM_ETCETERA_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ItemEtcetera {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x6];
    /* 0x1FE */ s16 getItemId;
} ItemEtcetera;

#define ITEMETCETERA_GET_TREASUREFLAG(thisx) (((thisx)->params >> 8) & 0x1F)

#ifdef __cplusplus
}
#endif

#endif
