/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Famos/z_en_famos.c.
 * EnFamos_AttackAim, in its own unit so the static and the NON_MATCHING slam in z_en_famos.cpp stay as they are.
 * `this` is `self`. The skeleton update is FUN_004cfab0. EnFamos_SetupAttack is inlined: the pitch is -0x4000 and
 * the timer is 6 (mm's 4, at 30 frames a second). The fall sound has SFX_FLAG folded in. */
#include "game/actors/En_Famos/z_en_famos.h"

#define NA_SE_EN_LAST1_FALL_OLD 0x10009FE

extern "C" {

static void EnFamos_SetupAttack(EnFamos* self) {
    self->actor.world.rot.x = -0x4000;
    self->collider1.base.atFlags |= AT_ON;
    self->stateTimer = 6;
    self->actionFunc = EnFamos_Attack;
}

void EnFamos_AttackAim(EnFamos* self, PlayState* play) {
    Actor_PlaySfx_Flagged(&self->actor, NA_SE_EN_LAST1_FALL_OLD);
    if (FUN_004cfab0(&self->skelAnime)) {
        EnFamos_SetupAttack(self);
    }
}
}
