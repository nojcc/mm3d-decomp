/* armcc 5.04 b82. NON_MATCHING: see EnSb_ReturnToIdle. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Sb/z_en_sb.c.
 * EnSb_ReturnToIdle, in its own unit so the matched functions in the other shellblade units are left alone.
 * `this` is `self`. */
#include "game/actors/En_Sb/z_en_sb.h"

extern "C" {

#ifdef NON_MATCHING
// 5 off, same length. The actor-plus-0x400 base is in r3 and the timer in r2; armcc has them the other way.

void EnSb_ReturnToIdle(EnSb* self, PlayState* play) {
    if (self->attackTimer != 0) {
        self->attackTimer--;
        if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
            self->actor.bgCheckFlags &= ~BGCHECKFLAG_GROUND;
            self->actor.speed = 0.0f;
        }
    } else if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
        self->actor.bgCheckFlags &= ~BGCHECKFLAG_GROUND;
        self->actionFunc = EnSb_Idle;
        self->actor.speed = 0.0f;
    }
}
#endif
}
