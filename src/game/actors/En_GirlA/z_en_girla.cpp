/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_GirlA/z_en_girla.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d. FUN_002b8a4c is mm's
 * EnGirlA_CanBuyShieldHero; the game has a second copy of its code (0x2B8B5C). FUN_002457c4 is mm's
 * EnGirlA_CanBuyFairy; the game has two more functions of its shape. */
#include "game/actors/En_GirlA/z_en_girla.h"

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
}
