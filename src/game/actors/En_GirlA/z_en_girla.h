// A shop item on display. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_GirlA/z_en_girla.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_GIRLA_H
#define MM3D_Z_EN_GIRLA_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

// The shop items, an EnGirlA's params, as far as they are named here.
typedef enum ShopItem {
    /* 0x02 */ SI_POTION_BLUE = 2
} ShopItem;

// MM3D reads only isEnabled, at mm's offset.
typedef struct StickDirectionPrompt {
    /* 0x00 */ char unk_00[0x34];
    /* 0x34 */ s32 isEnabled;
} StickDirectionPrompt; // size = 0x38

// mm's itemParams is at 0x1C2.
struct EnGirlA;

typedef void (*EnGirlARestockFunc)(PlayState*, struct EnGirlA*);

typedef struct EnGirlA {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x50];
    /* 0x248 */ u16 choiceTextId;
    /* 0x24A */ char unk_24A[0x2];
    /* 0x24C */ s32 getItemId;
    /* 0x250 */ s16 isOutOfStock;
    /* 0x252 */ char unk_252[0x6];
    /* 0x258 */ EnGirlARestockFunc restockFunc;
    /* 0x25C */ char unk_25C[0x16];
    /* 0x272 */ s16 itemParams;
} EnGirlA;

typedef enum {
    /* 0 */ CANBUY_RESULT_SUCCESS_1,
    /* 1 */ CANBUY_RESULT_SUCCESS_2,
    /* 2 */ CANBUY_RESULT_NO_ROOM,
    /* 3 */ CANBUY_RESULT_NEED_EMPTY_BOTTLE,
    /* 4 */ CANBUY_RESULT_NEED_RUPEES,
    /* 5 */ CANBUY_RESULT_CANNOT_GET_NOW,
    /* 6 */ CANBUY_RESULT_CANNOT_GET_NOW_2,
    /* 7 */ CANBUY_RESULT_NO_ROOM_2,
    /* 8 */ CANBUY_RESULT_ALREADY_HAVE,
    /* 9 */ CANBUY_RESULT_HAVE_BETTER
} EnGirlACanBuyResult;

#ifdef __cplusplus
}
#endif

#endif
