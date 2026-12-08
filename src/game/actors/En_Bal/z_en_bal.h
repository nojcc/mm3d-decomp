// Tingle, floating on his balloon and selling maps. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Bal/z_en_bal.h, as far as the functions in this directory read it. mm's PictoActor is the
// actor here; MM3D's actionFunc sits 0xBE0 bytes after mm's and purchaseMapId 0xA64 bytes after mm's.
#ifndef MM3D_Z_EN_BAL_H
#define MM3D_Z_EN_BAL_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

// The map Tingle sells; from zeldaret/mm's include/z64scene.h.
typedef enum TingleMapId {
    /* 0 */ TINGLE_MAP_CLOCK_TOWN,
    /* 1 */ TINGLE_MAP_WOODFALL,
    /* 2 */ TINGLE_MAP_SNOWHEAD,
    /* 3 */ TINGLE_MAP_ROMANI_RANCH,
    /* 4 */ TINGLE_MAP_GREAT_BAY,
    /* 5 */ TINGLE_MAP_STONE_TOWER
} TingleMapId;

struct EnBal;

typedef void (*EnBalActionFunc)(struct EnBal*, PlayState*);

typedef struct EnBal {
    /* 0x000 */ Actor actor; // mm's picto.actor
    /* 0x1F8 */ char unk_1F8[0xB74];
    /* 0xD6C */ EnBalActionFunc actionFunc;
    /* 0xD70 */ char unk_D70[0xA0];
    /* 0xE10 */ s16 purchaseMapId;
} EnBal;

void EnBal_OfferGetItem(EnBal* self, PlayState* play); // 0x31BB78
void EnBal_ThankYou(EnBal* self, PlayState* play);     // 0x3F5FE0

#ifdef __cplusplus
}
#endif

#endif
