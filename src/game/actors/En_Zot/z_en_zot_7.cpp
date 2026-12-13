/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Zot/z_en_zot.c.
 * func_80B97C40. `this` is `self`. */
#include "game/actors/En_Zot/z_en_zot.h"

extern "C" {

void func_80B97C40(EnZot* self, PlayState* play) {
    Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 2, 0x800, 0x100);
    self->actor.world.rot.y = self->actor.shape.rot.y;
    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        Message_CloseTextbox(play);
        self->actionFunc = func_80B97CC8;
    }
}
}
