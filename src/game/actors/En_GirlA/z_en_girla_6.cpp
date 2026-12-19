/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_GirlA/z_en_girla.c.
 * mm's EnGirlA_CanBuyNuts (named FUN_00242230: the game has two copies of its code), in its own unit so the matched
 * functions in the other units stay as they are. `this` is `self`. MM3D reads the nut count through Inventory_GetAmmo,
 * where mm reads AMMO(ITEM_DEKU_NUT). */
#include "game/actors/En_GirlA/z_en_girla.h"

extern "C" {

s32 FUN_00242230(PlayState* play, EnGirlA* self) {
    if ((CUR_CAPACITY(UPGRADE_NUTS) != 0) && (CUR_CAPACITY(UPGRADE_NUTS) <= Inventory_GetAmmo(ITEM_DEKU_NUT))) {
        return CANBUY_RESULT_NO_ROOM;
    }
    if (gCommonData.save.rupees < play->msgCtx.firstChoicePrice) {
        return CANBUY_RESULT_NEED_RUPEES;
    }
    if (Item_CheckObtainability(ITEM_DEKU_NUT) == ITEM_NONE) {
        return CANBUY_RESULT_SUCCESS_1;
    }
    return CANBUY_RESULT_SUCCESS_2;
}
}
