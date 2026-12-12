/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Dinofos/z_en_dinofos.c.
 * EnDinofos_Damaged. `this` is `self`. Its own copies of the three setups, which the matched functions
 * already inline. The fire start is FUN_00515538 of index 2 with a morph of -5, and the death is
 * FUN_0050f550 of index 9. Both store the action before the speed, and the death stores the speed
 * before world.rot.y. CutsceneManager_Queue's second argument is 1. */
#include "game/actors/En_Dinofos/z_en_dinofos.h"

extern "C" {

void EnDinofos_Damaged(EnDinofos* self, PlayState* play) {
    Math_StepToF(&self->actor.speed, 0.0f, 0.5f);
    if (SkelAnime_Update(&self->skelAnime) && (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND)) {
        if (self->actor.colChkInfo.health == 0) {
            if (self->actor.csId == CS_ID_NONE) {
                FUN_0050f550(&self->skelAnime, EN_DINOFOS_ANIM_DIE);
                self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
                Actor_PlaySfx(&self->actor, NA_SE_EN_RIZA_DEAD);
                self->actionFunc = EnDinofos_Die;
                self->actor.speed = 0.0f;
                self->actor.world.rot.y = self->actor.shape.rot.y;
            } else {
                CutsceneManager_Queue(self->actor.csId, 1);
                self->actionFunc = EnDinofos_PlayCutscene;
            }
        } else if (self->actor.xzDistToPlayer < 280.0f) {
            FUN_00515538(&self->skelAnime, EN_DINOFOS_ANIM_FIRE_START, -5.0f);
            self->actionFunc = EnDinofos_StartBreatheFire;
            self->bodyAndFireCollider.base.acFlags |= AC_ON;
            self->actor.speed = 0.0f;
            self->actor.world.rot.y = self->actor.shape.rot.y;
        } else {
            self->bodyAndFireCollider.base.acFlags |= AC_ON;
            EnDinofos_ChooseAction(self, play);
        }
    }
}
}
