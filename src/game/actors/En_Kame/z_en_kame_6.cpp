/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Kame/z_en_kame.c.
 * EnKame_Stunned, in its own unit so the one-caller statics in the other snapper units stay inlined.
 * MM3D's: the thaw and the struggle setup are inlined. The struggle setup stores the speed before the
 * collider flags. A dead snapper tails into EnKame_SetupDead with a null play. */
#include "game/actors/En_Kame/z_en_kame.h"

extern "C" {

static void EnKame_Thaw(EnKame* self, PlayState* play) {
    if (self->drawDmgEffType == ACTOR_DRAW_DMGEFF_FROZEN_NO_SFX) {
        self->drawDmgEffType = ACTOR_DRAW_DMGEFF_FIRE;
        self->collider.base.colMaterial = COL_MATERIAL_HIT6;
        self->drawDmgEffAlpha = 0.0f;
        Actor_SpawnIceEffects(play, &self->actor, self->bodyPartsPos, 10, 2, 0.3f, 0.2f);
        self->actor.flags |= ACTOR_FLAG_HOOKSHOT_PULLS_PLAYER;
    }
}

static void EnKame_SetupStruggle(EnKame* self) {
    FUN_00515538(&self->snapperSkelAnime, ENKAME_ANIM_WIGGLE_LEGS, -3.0f);
    self->actor.speed = 0.0f;
    self->collider.base.acFlags |= AC_ON;
    self->collider.base.acFlags &= ~AC_HARD;
    self->collider.base.colMaterial = COL_MATERIAL_HIT6;
    self->actionFunc = EnKame_Struggle;
}

void EnKame_Stunned(EnKame* self, PlayState* play) {
    if (self->stunTimer != 0) {
        self->stunTimer--;
    }
    if (self->stunTimer == 0) {
        EnKame_Thaw(self, play);
        if (self->actor.colChkInfo.health == 0) {
            EnKame_SetupDead(self, NULL);
        } else {
            self->actor.world.rot.y = self->actor.shape.rot.y;
            EnKame_SetupStruggle(self);
        }
    }
}
}
