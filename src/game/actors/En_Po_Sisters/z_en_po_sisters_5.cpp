/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Po_Sisters/z_en_po_sisters.c.
 * FUN_0027c49c is mm's EnPoSisters_Flee, with EnPoSisters_SetupSpinToInvis inlined. `this` is `self`. MM3D's: the frame
 * is tested at 2/3 speed (0x27C4D8), the speed is cleared before invisibleTimer is set (0x27C548), and that is 150
 * (0x27C544; mm's 100). */
#include "game/actors/En_Po_Sisters/z_en_po_sisters.h"

extern "C" {

static void EnPoSisters_SetupSpinToInvis(EnPoSisters* self) {
    FUN_0046bf8c(&self->skelAnime, (struct AnimationHeader*)5, 1.5f, 0.0f,
                 FUN_00240c0c(&self->skelAnime, (struct AnimationHeader*)5), ANIMMODE_ONCE, -3.0f);
    self->actor.speed = 0.0f;
    self->invisibleTimer = 150;
    self->actor.world.rot.y = self->actor.shape.rot.y;
    self->poSisterFlags &= ~(POE_SISTERS_FLAG_CHECK_Z_TARGET | POE_SISTERS_FLAG_CHECK_AC);
    Actor_PlaySfx(&self->actor, 0x10004DC);
    Actor_PlaySfx(&self->actor, 0x1000557);
    self->actionFunc = EnPoSisters_SpinToInvis;
}

void FUN_0027c49c(EnPoSisters* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
    Math_ScaledStepToS(&self->actor.world.rot.y, BINANG_ROT180(self->actor.yawTowardsPlayer), 0x71C);
    if (FUN_004cfac0(&self->skelAnime, 0.0f, 2.0f / 3.0f)) {
        DECR(self->fleeTimer);
    }

    if (self->actor.bgCheckFlags & BGCHECKFLAG_WALL) {
        self->actor.world.rot.y = self->actor.shape.rot.y;
        self->poSisterFlags |= POE_SISTERS_FLAG_UPDATE_SHAPE_ROT;
        EnPoSisters_SetupSpinToInvis(self);
    } else if ((self->fleeTimer == 0) && (self->actor.xzDistToPlayer > 480.0f)) {
        self->actor.world.rot.y = self->actor.shape.rot.y;
        FUN_002c315c(self);
    }
}
}
