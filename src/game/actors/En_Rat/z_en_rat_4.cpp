/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Rat/z_en_rat.c. EnRat_Bounced.
 * `this` is `self`.
 * MM3D's: the timer resets to 45, mm's 30. */
#include "game/actors/En_Rat/z_en_rat.h"

extern "C" {

void EnRat_Bounced(EnRat* self, PlayState* play) {
    self->actor.shape.rot.x -= 0x700;
    Math_StepToF(&self->actor.shape.yOffset, 1700.0f, 170.0f);
    self->timer--;
    if (self->timer == 0) {
        self->timer = 45;
    }
    if (self->actor.bgCheckFlags & (BGCHECKFLAG_GROUND | BGCHECKFLAG_WALL | BGCHECKFLAG_CEILING)) {
        EnRat_Explode(self, play);
    }
}
}
