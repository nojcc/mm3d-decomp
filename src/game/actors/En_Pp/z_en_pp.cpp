/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Pp/z_en_pp.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's frame count: the
 * ice holds its sound for 90 frames (mm's 60). EnPp_SetupCharge is static because MM3D inlines it. */
#include "game/actors/En_Pp/z_en_pp.h"

extern "C" {

static void EnPp_SetupCharge(EnPp* self) {
    self->secondaryTimer = self->timer = 0;
    self->actionVar.isCharging = false;
    EnPp_ChangeAnim(self, EN_PP_ANIM_TURN_TO_FACE_PLAYER);
    self->action = EN_PP_ACTION_CHARGE;
    self->actionFunc = EnPp_Charge;
}

void EnPp_StunnedOrFrozen(EnPp* self, PlayState* play) {
    if (self->drawDmgEffType == ACTOR_DRAW_DMGEFF_FROZEN_SFX) {
        if ((self->drawDmgEffTimer != 0) && (self->drawDmgEffTimer < 90)) {
            self->drawDmgEffType = ACTOR_DRAW_DMGEFF_FROZEN_NO_SFX;
        }
    }

    if ((self->secondaryTimer == 0) && (self->drawDmgEffTimer == 0)) {
        if ((self->drawDmgEffType == ACTOR_DRAW_DMGEFF_FROZEN_SFX) ||
            (self->drawDmgEffType == ACTOR_DRAW_DMGEFF_FROZEN_NO_SFX)) {
            Actor_SpawnIceEffects(play, &self->actor, self->bodyPartsPos, EN_PP_BODYPART_MAX, 2, 0.7f, 0.4f);
            self->drawDmgEffTimer = 0;
            self->drawDmgEffType = ACTOR_DRAW_DMGEFF_FIRE;
        }

        EnPp_SetupCharge(self);
    }
}
}
