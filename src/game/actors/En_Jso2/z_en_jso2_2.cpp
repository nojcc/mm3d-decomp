/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Jso2/z_en_jso2.c.
 * EnJso2_SpinAttack, in its own unit so the one-caller statics in z_en_jso2.cpp stay inlined.
 * MM3D's: the yaw step is 0x1770 scaled by 2/3. The jump-back setup is inlined, and it sets the
 * speed and the vertical velocity before it reverses the yaw. */
#include "game/actors/En_Jso2/z_en_jso2.h"

extern "C" {

static void EnJso2_SetupJumpBack(EnJso2* self) {
    EnJso2_ChangeAnim(self, EN_JSO2_ANIM_JUMP_BACK);
    self->actor.speed = 7.0f;
    self->actor.velocity.y = 20.0f;
    self->actor.world.rot.y = -self->actor.world.rot.y;
    self->isTeleporting = false;
    self->action = EN_JSO2_ACTION_JUMP_BACK;
    self->actionFunc = EnJso2_JumpBack;
}

void EnJso2_SpinAttack(EnJso2* self, PlayState* play) {
    self->actor.shape.rot.y -= 0x1770 * 2 / 3;
    Actor_SpawnFloorDustRing(play, &self->actor, &self->actor.world.pos, self->actor.shape.shadowScale, 1, 4.0f, 300, 5,
                             true);
    Math_SmoothStepToS(&self->actor.world.rot.y, self->actor.yawTowardsPlayer, 1, 0xFA0, 0x14);

    if ((self->attackTimer == 0) || (self->rightSwordCollider.base.atFlags & AT_HIT) ||
        (self->rightSwordCollider.base.atFlags & AT_BOUNCED) || (self->leftSwordCollider.base.atFlags & AT_HIT) ||
        (self->leftSwordCollider.base.atFlags & AT_BOUNCED)) {
        self->rightSwordCollider.base.atFlags &= ~(AT_HIT | AT_BOUNCED);
        self->leftSwordCollider.base.atFlags &= ~(AT_HIT | AT_BOUNCED);
        EnJso2_SetupJumpBack(self);
    }
}
}
