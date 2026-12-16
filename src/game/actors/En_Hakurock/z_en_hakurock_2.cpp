/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Hakurock/z_en_hakurock.c.
 * EnHakurock_SetupWaitForSignal, in its own unit: z_en_hakurock.cpp calls it out of line. Body as mm's but for
 * `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: it also clears 0x4400 in the collider element's
 * AC damage flags. */
#include "game/actors/En_Hakurock/z_en_hakurock.h"

extern "C" {

void EnHakurock_SetupWaitForSignal(EnHakurock* self) {
    self->actor.bgCheckFlags &= ~BGCHECKFLAG_GROUND;
    self->collider.base.atFlags &= ~AT_HIT;
    self->collider.base.ocFlags1 &= ~OC1_HIT;
    self->actor.draw = NULL;
    self->actor.params = EN_HAKUROCK_TYPE_NONE;
    self->actionFunc = EnHakurock_WaitForSignal;
    self->collider.elem.acDmgInfo.dmgFlags &= ~0x4400;
}
}
