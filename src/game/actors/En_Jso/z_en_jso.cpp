/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Jso/z_en_jso.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: EnJso_SetupDashAttack
 * is static (MM3D inlines it), the spin steps rot.x by mm's 0x1770 times 2/3 and the dash lasts 60 frames, mm's 40 (30
 * frames a second). On landing MM3D does not zero speed and velocity.y
 * first, as mm does before the dash setup sets them. */
#include "game/actors/En_Jso/z_en_jso.h"

extern "C" {

#ifdef NON_MATCHING
// 3 words off: the velocity.y > 0.0f test loads velocity.y into s0 and 0.0f into s1, the game the other way round;
// the store order in EnJso_SetupDashAttack is the game's.
static void EnJso_SetupDashAttack(EnJso* self) {
    self->action = EN_JSO_ACTION_DASH_ATTACK;
    self->actor.speed = 15.0f;
    self->attackMovementTimer = 60;
    self->actor.velocity.y = 13.0f;
    self->bodyCollider.base.colMaterial = COL_MATERIAL_HIT2;
    self->bodyCollider.base.acFlags &= ~AC_HARD;
    Actor_PlaySfx(&self->actor, NA_SE_EN_ANSATSUSYA_ENTRY);
    Actor_PlaySfx(&self->actor, NA_SE_EN_ANSATSUSYA_DASH_2);
    self->actionFunc = EnJso_DashAttack;
}

void EnJso_SpinBeforeAttack(EnJso* self, PlayState* play) {
    self->actor.world.rot.x += 0x1770 * 2 / 3;
    Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 0xA, 0xFA0, 0x14);

    if (self->actor.velocity.y > 0.0f) {
        return;
    }

    if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
        self->actor.world.rot.x = 0;
        self->actor.world.rot.y = self->actor.shape.rot.y = self->actor.yawTowardsPlayer;
        EnJso_SetupDashAttack(self);
    }
}
#endif
}
