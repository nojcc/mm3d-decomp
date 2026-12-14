/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Gg2/z_en_gg2.c.
 * func_80B3B0A0 in its own unit. Closing the text is FUN_001d17fc(MessageMgr_Get()->window, 1), where mm sets
 * msgMode and stateTimer. The next action is FUN_003cea40, mm's func_80B3B5D4. `this` is `self`. */
#include "game/actors/En_Gg2/z_en_gg2.h"

extern "C" {

void func_80B3B0A0(EnGg2* self, PlayState* play) {
    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        FUN_001d17fc(MessageMgr_Get()->window, 1);
        self->unk_2F0 = 0;
        self->actionFunc = FUN_003cea40;
    }
}
}
