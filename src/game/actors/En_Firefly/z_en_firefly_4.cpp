/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Firefly/z_en_firefly.c.
 * EnFirefly_Fall. `this` is `self`. MM3D's: it does not set colorFilterTimer; the skeleton is updated
 * (0x278FF8); rot.x steps to 0, and yOffset to 3400, whatever the effect, and rot.y is left alone (0x279014, 0x279028;
 * mm's rot.x steps to 0x6800); and its dying animation is set with yOffset at 3400 and rot.x at 0 (0x279098 to
 * 0x2790AC). */
#include "game/actors/En_Firefly/z_en_firefly.h"

extern "C" {

static void EnFirefly_SpawnIceEffects(EnFirefly* self, PlayState* play) {
    if (self->drawDmgEffType == ACTOR_DRAW_DMGEFF_FROZEN_NO_SFX) {
        self->drawDmgEffType = ACTOR_DRAW_DMGEFF_FIRE;
        self->drawDmgEffAlpha = 0.0f;
        Actor_SpawnIceEffects(play, &self->actor, self->bodyPartsPos, KEESE_BODYPART_MAX, 2, 0.2f, 0.2f);
    }
}

static void EnFirefly_SetupDie(EnFirefly* self) {
    self->timer = 15;
    self->actor.speed = 0.0f;
    self->actor.shape.yOffset = 3400.0f;
    self->actor.shape.rot.x = 0;
    FUN_0050f550(&self->skelAnime, (struct AnimationHeader*)2);
    self->actionFunc = EnFirefly_Die;
}

void EnFirefly_Fall(EnFirefly* self, PlayState* play) {
    Math_StepToF(&self->actor.speed, 0.0f, 0.5f);
    SkelAnime_Update(&self->skelAnime);

    if (!(self->actor.flags & ACTOR_FLAG_ATTACHED_TO_ARROW)) {
        Math_ScaledStepToS(&self->actor.shape.rot.x, 0, 0x200);
        Math_StepToF(&self->actor.shape.yOffset, 3400.0f, 400.0f);

        if ((self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) || (self->actor.floorHeight == BGCHECK_Y_MIN)) {
            EnFirefly_SpawnIceEffects(self, play);
            EnFirefly_SetupDie(self);
        }
    }
}
}
