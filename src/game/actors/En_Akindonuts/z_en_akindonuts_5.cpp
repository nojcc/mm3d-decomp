/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Akindonuts/z_en_akindonuts.c.
 * func_80BEF18C, in its own unit so the statics in z_en_akindonuts.cpp stay inlined. `this` is `self`.
 * The candidate named this EnKz_StartTimer. Closing the text is FUN_001d17fc(MessageMgr_Get()->window, 1),
 * where mm sets msgMode and stateTimer. */
#include "game/actors/En_Akindonuts/z_en_akindonuts.h"

extern "C" {

void func_80BEF18C(EnAkindonuts* self, PlayState* play) {
    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        FUN_001d17fc(MessageMgr_Get()->window, 1);
        self->unk_33C = 0;
        self->actionFunc = func_80BEEE10;
    }
}
}
