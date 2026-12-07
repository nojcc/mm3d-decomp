/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Pp/z_en_pp.c: EnPp_Bounced, which
 * calls EnPp_SetupCharge out of line where z_en_pp.cpp's EnPp_StunnedOrFrozen inlines it. Body as mm's but for
 * `this`, which is `self` in C++ as in zeldaret/oot3d. */
#include "game/actors/En_Pp/z_en_pp.h"

extern "C" {

void EnPp_Bounced(EnPp* self, PlayState* play) {
    Math_ApproachF(&self->actor.world.pos.x, self->targetPos.x, 0.5f,
                   fabsf(Math_SinS(self->targetRotY) * self->chargeAndBounceSpeed));
    Math_ApproachF(&self->actor.world.pos.z, self->targetPos.z, 0.5f,
                   fabsf(Math_CosS(self->targetRotY) * self->chargeAndBounceSpeed));
    Math_ApproachZeroF(&self->chargeAndBounceSpeed, 0.3f, 0.2f);
    if ((self->timer == 0) && (EnPp_PointlessPosCheck(self))) {
        EnPp_SetupCharge(self);
    }
}
}
