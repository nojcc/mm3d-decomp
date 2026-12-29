// A shop item on display. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_GirlA/z_en_girla.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_GIRLA_H
#define MM3D_Z_EN_GIRLA_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

// The shop items, an EnGirlA's params.
typedef enum ShopItem {
    /* 0x00 */ SI_POTION_RED_1,
    /* 0x01 */ SI_POTION_GREEN_1,
    /* 0x02 */ SI_POTION_BLUE,
    /* 0x03 */ SI_FAIRY_1,
    /* 0x04 */ SI_ARROWS_LARGE_1,
    /* 0x05 */ SI_POTION_GREEN_2,
    /* 0x06 */ SI_SHIELD_HERO_1,
    /* 0x07 */ SI_STICK_1,
    /* 0x08 */ SI_ARROWS_MEDIUM_1,
    /* 0x09 */ SI_NUTS_1,
    /* 0x0A */ SI_POTION_RED_2,
    /* 0x0B */ SI_FAIRY_2,
    /* 0x0C */ SI_ARROWS_MEDIUM_2,
    /* 0x0D */ SI_ARROWS_LARGE_2,
    /* 0x0E */ SI_POTION_GREEN_3,
    /* 0x0F */ SI_NUTS_2,
    /* 0x10 */ SI_STICK_2,
    /* 0x11 */ SI_SHIELD_HERO_2,
    /* 0x12 */ SI_POTION_RED_3,
    /* 0x13 */ SI_MASK_ALL_NIGHT,
    /* 0x14 */ SI_BOMB_BAG_20_1,
    /* 0x15 */ SI_BOMB_BAG_30_1,
    /* 0x16 */ SI_BOMB_BAG_40,
    /* 0x17 */ SI_BOMB_BAG_20_2,
    /* 0x18 */ SI_BOMB_BAG_30_2,
    /* 0x19 */ SI_BOMBCHU,
    /* 0x1A */ SI_BOMB_1,
    /* 0x1B */ SI_SHIELD_HERO_3,
    /* 0x1C */ SI_ARROWS_SMALL_1,
    /* 0x1D */ SI_POTION_RED_4,
    /* 0x1E */ SI_BOMB_2,
    /* 0x1F */ SI_ARROWS_SMALL_2,
    /* 0x20 */ SI_POTION_RED_5,
    /* 0x21 */ SI_BOMB_3,
    /* 0x22 */ SI_ARROWS_SMALL_3,
    /* 0x23 */ SI_POTION_RED_6,
    /* 0x24 */ SI_BOTTLE,
    /* 0x25 */ SI_SWORD_GREAT_FAIRY,
    /* 0x26 */ SI_SWORD_KOKIRI,
    /* 0x27 */ SI_SWORD_RAZOR,
    /* 0x28 */ SI_SWORD_GILDED,
    /* 0x29 */ SI_SHIELD_HERO_4,
    /* 0x2A */ SI_SHIELD_MIRROR,
    /* 0x2B */ SI_MAX
} ShopItem;

// MM3D reads only isEnabled, at mm's offset.
typedef struct StickPromptColor {
    /* 0x0 */ s32 r;
    /* 0x4 */ s32 g;
    /* 0x8 */ s32 b;
    /* 0xC */ s32 a;
} StickPromptColor; // mm's Color_RGBAu32

typedef struct StickDirectionPrompt {
    /* 0x00 */ StickPromptColor stickColor;
    /* 0x10 */ f32 stickTexX;
    /* 0x14 */ f32 stickTexY;
    /* 0x18 */ StickPromptColor arrowColor;
    /* 0x28 */ f32 arrowTexX;
    /* 0x2C */ f32 arrowTexY;
    /* 0x30 */ f32 texZ;
    /* 0x34 */ s32 isEnabled;
} StickDirectionPrompt; // size = 0x38

// mm's layout, 0xB0 bytes later (mm's itemParams is at 0x1C2).
struct EnGirlA;

typedef void (*EnGirlARestockFunc)(PlayState*, struct EnGirlA*);
typedef void (*EnGirlABoughtFunc)(PlayState*, struct EnGirlA*);
typedef void (*EnGirlAActionFunc)(struct EnGirlA*, PlayState*);
typedef s32 (*EnGirlACanBuyFunc)(PlayState*, struct EnGirlA*);
typedef void (*EnGirlAShopActionFunc)(PlayState*, struct EnGirlA*);

typedef struct EnGirlA {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x40];
    /* 0x238 */ EnGirlAActionFunc actionFunc;
    /* 0x23C */ s8 objectSlot; // mm's objectSlot
    /* 0x23D */ char unk_23D[0x3];
    /* 0x240 */ EnGirlAActionFunc mainActionFunc; // mm's mainActionFunc
    /* 0x244 */ char unk_244[0x4];
    /* 0x248 */ u16 choiceTextId;
    /* 0x24A */ char unk_24A[0x2];
    /* 0x24C */ s32 getItemId;
    /* 0x250 */ s16 isOutOfStock;
    /* 0x252 */ char unk_252[0x2];
    /* 0x254 */ EnGirlABoughtFunc boughtFunc;
    /* 0x258 */ EnGirlARestockFunc restockFunc;
    /* 0x25C */ s16 isSelected;
    /* 0x25E */ char unk_25E[0x2];
    /* 0x260 */ s16 rotY;
    /* 0x262 */ char unk_262[0x2];
    /* 0x264 */ EnGirlACanBuyFunc canBuyFunc;
    /* 0x268 */ EnGirlAShopActionFunc buyFunc;
    /* 0x26C */ EnGirlAShopActionFunc buyFanfareFunc;
    /* 0x270 */ char unk_270[0x2];
    /* 0x272 */ s16 itemParams;
} EnGirlA;

typedef struct ShopItemEntry {
    /* 0x00 */ s16 objectId;
    /* 0x02 */ char unk_02[0x1A];
} ShopItemEntry; // size = 0x1C

extern ShopItemEntry D_00676EF4[]; // mm's sShopItemEntries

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

s32 FUN_002658f0(PlayState* play, EnGirlA* self); // 0x2658F0, mm's EnGirlA_CanBuyStick
void FUN_003fad24(Actor* thisx, PlayState* play); // 0x3FAD24, mm's EnGirlA_Update

#ifdef __cplusplus
}
#endif

#endif
