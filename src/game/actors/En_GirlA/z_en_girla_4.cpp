/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_GirlA/z_en_girla.c.
 * FUN_0036b8c8 is one of the three copies of mm's EnGirlA_CanBuyFairy. Its own unit, so the matched
 * functions in the other units stay as they are. `this` is `self`. */
#include "game/actors/En_GirlA/z_en_girla.h"

extern "C" {

s32 FUN_0036b8c8(PlayState* play, EnGirlA* self) {
    if (!Inventory_HasEmptyBottle()) {
        return CANBUY_RESULT_NEED_EMPTY_BOTTLE;
    }
    if (gCommonData.save.rupees < play->msgCtx.firstChoicePrice) {
        return CANBUY_RESULT_NEED_RUPEES;
    }
    return CANBUY_RESULT_SUCCESS_2;
}
}
