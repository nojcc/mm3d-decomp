/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_GirlA/z_en_girla.c.
 * FUN_002b8b5c is the second copy of the shield can-buy. The same body is FUN_002b8a4c (mm's
 * EnGirlA_CanBuyShieldHero); this address is mm's EnGirlA_CanBuyShieldMirror. Its own unit, so the
 * matched functions in the other units stay as they are. `this` is `self`. */
#include "game/actors/En_GirlA/z_en_girla.h"

extern "C" {

s32 FUN_002b8b5c(PlayState* play, EnGirlA* self) {
    if (GET_CUR_EQUIP_VALUE(EQUIP_TYPE_SHIELD) != EQUIP_VALUE_SHIELD_NONE) {
        return CANBUY_RESULT_NO_ROOM;
    }
    if (gCommonData.save.rupees < play->msgCtx.firstChoicePrice) {
        return CANBUY_RESULT_NEED_RUPEES;
    }
    return CANBUY_RESULT_SUCCESS_1;
}
}
