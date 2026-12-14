/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Sellnuts/z_en_sellnuts.c.
 * func_80ADBFA0, in its own unit so func_80ADCFE8 stays inlined into the matched functions.
 * `this` is `self`. The text closes with FUN_001d17fc(MessageMgr_Get()->window, 1). */
#include "game/actors/En_Sellnuts/z_en_sellnuts.h"

#define ENSELLNUTS_ANIM_0 0

extern "C" {

void func_80ADBFA0(EnSellnuts* self, PlayState* play) {
    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        FUN_001d17fc(MessageMgr_Get()->window, 1);
        if (self->animIndex == ENSELLNUTS_ANIM_0) {
            self->actionFunc = func_80ADB544;
        } else {
            self->actionFunc = func_80ADB0D8;
        }
    }
}
}
