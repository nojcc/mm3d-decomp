/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Kaizoku/z_en_kaizoku.c.
 * `this` is `self` in C++ as in zeldaret/oot3d. EnKaizoku_Stunned's 90 is mm's 60 scaled for 30 frames a second, and it
 * sets the hookshot flag before it clears the damage effect. */
#include "game/actors/En_Kaizoku/z_en_kaizoku.h"

extern "C" {

void EnKaizoku_Stunned(EnKaizoku* self, PlayState* play) {
    if (self->drawDmgEffType == ACTOR_DRAW_DMGEFF_FROZEN_SFX) {
        if ((self->drawDmgEffTimer != 0) && (self->drawDmgEffTimer < 90)) {
            self->drawDmgEffType = ACTOR_DRAW_DMGEFF_FROZEN_NO_SFX;
        }
    }

    if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND_TOUCH) {
        self->actor.speed = 0.0f;
    }

    if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
        if (self->actor.speed < 0.0f) {
            self->actor.speed += 0.05f;
        }
    }

    if ((self->iceTimer == 0) && (self->drawDmgEffTimer == 0) &&
        !CHECK_FLAG_ALL(self->actor.flags, ACTOR_FLAG_HOOKSHOT_ATTACHED) &&
        (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND)) {
        self->animationsDisabled = false;
        EnKaizoku_ReactToPlayer(self, play, true);

        if ((self->drawDmgEffType == ACTOR_DRAW_DMGEFF_FROZEN_SFX) ||
            (self->drawDmgEffType == ACTOR_DRAW_DMGEFF_FROZEN_NO_SFX)) {
            Actor_SpawnIceEffects(play, &self->actor, self->bodyPartsPos, KAIZOKU_BODYPART_MAX, 2, 0.7f, 0.4f);
            self->actor.flags |= ACTOR_FLAG_HOOKSHOT_PULLS_PLAYER;
            self->drawDmgEffTimer = 0;
            self->drawDmgEffType = ACTOR_DRAW_DMGEFF_FIRE;
        }
    }
}
}
