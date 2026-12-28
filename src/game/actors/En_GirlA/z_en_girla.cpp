/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_GirlA/z_en_girla.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d, and as
 * noted below. FUN_002b8a4c is mm's
 * EnGirlA_CanBuyShieldHero; the game has a second copy of its code (0x2B8B5C). FUN_002457c4 is mm's
 * EnGirlA_CanBuyFairy; the game has two more functions of its shape.
 * FUN_002422e8 is mm's EnGirlA_BuyStick (item 8). FUN_0024aaa0 gives ITEM_MAGIC_BEANS; the list pairs it with
 * EnGirlA_BuyBottle. FUN_00299cd8 is mm's EnGirlA_BuyShieldHero (item 0x51). FUN_0052af34 is mm's EnGirlA_BuyBombs and
 * FUN_00548524 is mm's EnGirlA_BuySword; each has the same code shape as another game function. In both, mm's switch on
 * itemParams is an if/else chain of the same tests (the switch loads itemParams into r0, the game into r1).
 * EnGirlA_Update2: mm's EnGirlA_TrySetMaskItemDescription (returns false) is inlined to nothing.
 * FUN_0029a294 is mm's EnGirlA_BuyShieldMirror (item 0x52, 0x29A29C), FUN_002bb9ec its EnGirlA_BuyMaskAllNight
 * (item 0x38, 0x2BB9F4) and FUN_0031b44c its EnGirlA_BuyBottle: the one-item buys share a shape.
 * FUN_002658f0 is mm's EnGirlA_CanBuyStick, the canBuy of sShopItemEntries entries 7 and 16 (0x676FC8, 0x6770C4),
 * whose buy is FUN_002422e8; the canBuy of entry 9, FUN_00242230 (mm's EnGirlA_CanBuyNuts), has its code shape. mm's
 * AMMO is Inventory_GetAmmo and UPG_DEKU_STICKS is UPGRADE_STICKS. FUN_003fad24 is mm's EnGirlA_Update, the update slot
 * of the profile at 0x676ED4. */
#include "game/actors/En_GirlA/z_en_girla.h"

#define ITEM_SHIELD_HERO 0x51

extern "C" {

s32 EnGirlA_CanBuyPotionBlue(PlayState* play, EnGirlA* self) {
    if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_GAVE_KOTAKE_MUSHROOM)) {
        return CANBUY_RESULT_CANNOT_GET_NOW;
    }
    if (!Inventory_HasEmptyBottle()) {
        return CANBUY_RESULT_NEED_EMPTY_BOTTLE;
    }
    if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_FREE_BLUE_POTION)) {
        return CANBUY_RESULT_SUCCESS_2;
    }
    if (gCommonData.save.rupees < play->msgCtx.firstChoicePrice) {
        return CANBUY_RESULT_NEED_RUPEES;
    }
    return CANBUY_RESULT_SUCCESS_2;
}

s32 FUN_002457c4(PlayState* play, EnGirlA* self) {
    if (!Inventory_HasEmptyBottle()) {
        return CANBUY_RESULT_NEED_EMPTY_BOTTLE;
    }
    if (gCommonData.save.rupees < play->msgCtx.firstChoicePrice) {
        return CANBUY_RESULT_NEED_RUPEES;
    }
    return CANBUY_RESULT_SUCCESS_2;
}

s32 FUN_002658f0(PlayState* play, EnGirlA* self) {
    if ((CUR_CAPACITY(UPGRADE_STICKS) != 0) && (Inventory_GetAmmo(ITEM_DEKU_STICK) >= CUR_CAPACITY(UPGRADE_STICKS))) {
        return CANBUY_RESULT_NO_ROOM;
    }
    if (gCommonData.save.rupees < play->msgCtx.firstChoicePrice) {
        return CANBUY_RESULT_NEED_RUPEES;
    }
    if (Item_CheckObtainability(ITEM_DEKU_STICK) == ITEM_NONE) {
        return CANBUY_RESULT_SUCCESS_1;
    }
    return CANBUY_RESULT_SUCCESS_2;
}

s32 FUN_002b8a4c(PlayState* play, EnGirlA* self) {
    if (GET_CUR_EQUIP_VALUE(EQUIP_TYPE_SHIELD) != EQUIP_VALUE_SHIELD_NONE) {
        return CANBUY_RESULT_NO_ROOM;
    }
    if (gCommonData.save.rupees < play->msgCtx.firstChoicePrice) {
        return CANBUY_RESULT_NEED_RUPEES;
    }
    return CANBUY_RESULT_SUCCESS_1;
}

s32 EnGirlA_CanBuyBombBag30BombShop(PlayState* play, EnGirlA* self) {
    if (GET_CUR_UPG_VALUE(UPGRADE_BOMB_BAG) == 2) {
        return CANBUY_RESULT_ALREADY_HAVE;
    }
    if (GET_CUR_UPG_VALUE(UPGRADE_BOMB_BAG) == 3) {
        return CANBUY_RESULT_HAVE_BETTER;
    }
    if (gCommonData.save.rupees < play->msgCtx.firstChoicePrice) {
        return CANBUY_RESULT_NEED_RUPEES;
    }
    return CANBUY_RESULT_SUCCESS_1;
}

void EnGirlA_BuyArrows(PlayState* play, EnGirlA* self) {
    Inventory_ChangeAmmo(ITEM_BOW, self->itemParams);
    Rupees_ChangeBy(-play->msgCtx.firstChoicePrice);
}

void EnGirlA_BuyBottleItem(PlayState* play, EnGirlA* self) {
    switch (self->actor.params) {
        case SI_POTION_RED_1:
        case SI_POTION_RED_2:
        case SI_POTION_RED_3:
        case SI_POTION_RED_4:
        case SI_POTION_RED_5:
        case SI_POTION_RED_6:
            Item_Give(play, ITEM_POTION_RED);
            break;

        case SI_POTION_GREEN_1:
        case SI_POTION_GREEN_2:
        case SI_POTION_GREEN_3:
            Item_Give(play, ITEM_POTION_GREEN);
            break;

        case SI_POTION_BLUE:
            Item_Give(play, ITEM_POTION_BLUE);
            break;

        case SI_FAIRY_1:
        case SI_FAIRY_2:
            Item_Give(play, ITEM_FAIRY);
            break;

        default:
            break;
    }
    Rupees_ChangeBy(-play->msgCtx.firstChoicePrice);
}

// mm's EnGirlA_BuyStick. The one-item shop buys share a shape; the item is the deku stick.
void FUN_002422e8(PlayState* play, EnGirlA* self) {
    Item_Give(play, ITEM_DEKU_STICK);
    Rupees_ChangeBy(-play->msgCtx.firstChoicePrice);
}

// The one-item shop buys share this shape. Two entries past SI_MAX (0x6773BC, 0x6773D8) point here, and the
// item is the magic beans. mm has no buy of this item.
void FUN_0024aaa0(PlayState* play, EnGirlA* self) {
    Item_Give(play, ITEM_MAGIC_BEANS);
    Rupees_ChangeBy(-play->msgCtx.firstChoicePrice);
}

// mm's EnGirlA_BuyShieldHero. The one-item shop buys share a shape; the item is the hero's shield.
void FUN_00299cd8(PlayState* play, EnGirlA* self) {
    Item_Give(play, ITEM_SHIELD_HERO);
    Rupees_ChangeBy(-play->msgCtx.firstChoicePrice);
}

void EnGirlA_BuyNuts(PlayState* play, EnGirlA* self) {
    switch (self->itemParams) {
        case 5:
            Item_Give(play, ITEM_DEKU_NUTS_5);
            break;

        case 10:
            Item_Give(play, ITEM_DEKU_NUTS_10);
            break;

        default:
            break;
    }
    Rupees_ChangeBy(-play->msgCtx.firstChoicePrice);
}

void EnGirlA_BuyBombBag(PlayState* play, EnGirlA* self) {
    //! @bug: Bomb Bag parameters in sShopItemEntries are 1 2 3, not 20 21 22
    switch (self->itemParams) {
        case 20:
            Item_Give(play, ITEM_BOMB_BAG_20);
            break;

        case 21:
            Item_Give(play, ITEM_BOMB_BAG_30);
            break;

        case 22:
            Item_Give(play, ITEM_BOMB_BAG_40);
            break;

        default:
            break;
    }
    Rupees_ChangeBy(-play->msgCtx.firstChoicePrice);
}

void FUN_0052af34(PlayState* play, EnGirlA* self) {
    if (self->itemParams == 5) {
        Item_Give(play, ITEM_BOMBS_5);
    } else if (self->itemParams == 10) {
        Item_Give(play, ITEM_BOMBS_10);
    } else if (self->itemParams == 20) {
        Item_Give(play, ITEM_BOMBS_20);
    } else if (self->itemParams == 30) {
        Item_Give(play, ITEM_BOMBS_30);
    }
    Rupees_ChangeBy(-play->msgCtx.firstChoicePrice);
}

void FUN_00548524(PlayState* play, EnGirlA* self) {
    if (self->itemParams == 1) {
        Item_Give(play, ITEM_SWORD_KOKIRI);
    } else if (self->itemParams == 2) {
        Item_Give(play, ITEM_SWORD_RAZOR);
    } else if (self->itemParams == 3) {
        Item_Give(play, ITEM_SWORD_GILDED);
    } else if (self->itemParams == 4) {
        Item_Give(play, ITEM_SWORD_GREAT_FAIRY);
    }
    Rupees_ChangeBy(-play->msgCtx.firstChoicePrice);
}

static s32 EnGirlA_TrySetMaskItemDescription(EnGirlA* self, PlayState* play) {
    return false;
}

void EnGirlA_Update2(EnGirlA* self, PlayState* play) {
    Actor_SetScale(&self->actor, 0.25f);
    self->actor.shape.yOffset = 24.0f;
    self->actor.shape.shadowScale = 4.0f;
    EnGirlA_TrySetMaskItemDescription(self, play);
    self->actionFunc(self, play);
    Actor_SetFocus(&self->actor, 5.0f);
    self->actor.shape.rot.x = 0;
    if (self->isSelected) {
        self->rotY += 0x1F4;
    } else {
        Math_SmoothStepToS(&self->rotY, 0, 0xA, 0x7D0, 0);
    }
}

void FUN_0029a294(PlayState* play, EnGirlA* self) {
    Item_Give(play, ITEM_SHIELD_MIRROR);
    Rupees_ChangeBy(-play->msgCtx.firstChoicePrice);
}

void FUN_002bb9ec(PlayState* play, EnGirlA* self) {
    Item_Give(play, ITEM_MASK_ALL_NIGHT);
    Rupees_ChangeBy(-play->msgCtx.firstChoicePrice);
}

void FUN_0031b44c(PlayState* play, EnGirlA* self) {
    Item_Give(play, ITEM_BOTTLE);
    Rupees_ChangeBy(-play->msgCtx.firstChoicePrice);
}

void FUN_003fad24(Actor* thisx, PlayState* play) {
    EnGirlA* self = (EnGirlA*)thisx;

    self->mainActionFunc(self, play);
}
}
