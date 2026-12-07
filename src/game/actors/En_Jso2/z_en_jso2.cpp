/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Jso2/z_en_jso2.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: EnJso2_SetupDashAttack
 * is static (MM3D inlines it), the spin steps rot.x by mm's 0x1770 times 2/3 and the dash lasts 60 frames, mm's 40, and
 * the frozen effect ends below an alpha of 90, mm's 60 (30 frames a second). On landing MM3D does not zero speed and
 * velocity.y first, as mm does before the dash setup sets them. */
#include "game/actors/En_Jso2/z_en_jso2.h"

extern "C" {

#ifdef NON_MATCHING
// 3 words off: the velocity.y > 0.0f test loads velocity.y into s0 and 0.0f into s1, the game the other way round;
// the store order in EnJso2_SetupDashAttack is the game's.
static void EnJso2_SetupDashAttack(EnJso2* self) {
    self->actor.speed = 15.0f;
    self->attackMovementTimer = 60;
    self->actor.velocity.y = 13.0f;
    self->bodyCollider.base.acFlags |= AC_HARD;
    Actor_PlaySfx(&self->actor, NA_SE_EN_ANSATSUSYA_ENTRY);
    Actor_PlaySfx(&self->actor, NA_SE_EN_ANSATSUSYA_DASH_2);
    self->action = EN_JSO2_ACTION_DASH_ATTACK;
    self->actionFunc = EnJso2_DashAttack;
}

void EnJso2_SpinBeforeAttack(EnJso2* self, PlayState* play) {
    self->actor.world.rot.x += 0x1770 * 2 / 3;
    Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 0xA, 0xFA0, 0x14);

    if (self->actor.velocity.y > 0.0f) {
        return;
    }

    if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
        self->actor.world.rot.x = 0;
        self->actor.world.rot.y = self->actor.shape.rot.y = self->actor.yawTowardsPlayer;
        EnJso2_SetupDashAttack(self);
    }
}
#endif

#ifdef NON_MATCHING
// 9 words off.
static void EnJso2_SetupJumpBack(EnJso2* self) {
    EnJso2_ChangeAnim(self, EN_JSO2_ANIM_JUMP_BACK);
    self->actor.world.rot.y = -self->actor.world.rot.y;
    self->isTeleporting = false;
    self->action = EN_JSO2_ACTION_JUMP_BACK;
    self->actor.speed = 7.0f;
    self->actor.velocity.y = 20.0f;
    self->actionFunc = EnJso2_JumpBack;
}

void EnJso2_Stunned(EnJso2* self, PlayState* play) {
    if (self->drawDmgEffType == ACTOR_DRAW_DMGEFF_FROZEN_SFX) {
        if ((self->drawDmgEffAlpha != 0) && (self->drawDmgEffAlpha < 90)) {
            self->drawDmgEffType = ACTOR_DRAW_DMGEFF_FROZEN_NO_SFX;
        }
    }

    if ((self->timer == 0) && (self->drawDmgEffAlpha == 0)) {
        if ((self->drawDmgEffType == ACTOR_DRAW_DMGEFF_FROZEN_SFX) ||
            (self->drawDmgEffType == ACTOR_DRAW_DMGEFF_FROZEN_NO_SFX)) {
            Actor_SpawnIceEffects(play, &self->actor, self->bodyPartsPos, EN_JSO2_BODYPART_MAX, 2, 0.7f, 0.4f);
            self->drawDmgEffAlpha = 0;
            self->drawDmgEffType = ACTOR_DRAW_DMGEFF_FIRE;
        }

        EnJso2_SetupJumpBack(self);
    }
}
#endif
}
