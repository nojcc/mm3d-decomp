/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Dnh/z_en_dnh.c.
 * func_80A50F38, in its own unit so the statics of z_en_dnh.cpp stay inlined.
 * `this` is `self`. */
#include "game/actors/En_Dnh/z_en_dnh.h"

extern "C" {

void func_80A50F38(EnDnh* self, PlayState* play) {
    if (MsgEvent_RunScript(&self->actor, play, self->msgScript, self->msgScriptCallback, &self->msgScriptPos)) {
        SubS_SetOfferMode(&self->unk18C, SUBS_OFFER_MODE_ONSCREEN, SUBS_OFFER_MODE_MASK);
        self->msgScriptPos = 0;
        self->unk198 = 0;
        self->actionFunc = EnDnh_DoNothing;
    }
}
}
