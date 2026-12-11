/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Trt2/z_en_trt2.c.
 * func_80AD3E34 in its own unit so it does not reschedule the matched functions in z_en_trt2.cpp. Closing the
 * text is FUN_001d17fc(MessageMgr_Get()->window, 1), where mm sets msgMode and stateTimer. */
#include "game/actors/En_Trt2/z_en_trt2.h"

extern "C" {

void func_80AD3E34(EnTrt2* self, PlayState* play) {
    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        if (Inventory_HasEmptyBottle()) {
            FUN_001d17fc(MessageMgr_Get()->window, 1);
            self->unk_FF2 = 12;
        } else {
            SET_WEEKEVENTREG(WEEKEVENTREG_FAILED_RECEIVED_RED_POTION_FOR_KOUME_WOODS);
            self->unk_FE8 = 0x88E;
            Message_StartTextbox(play, self->unk_FE8, &self->actor);
            self->unk_FF2 = 10;
        }
    }
}
}
