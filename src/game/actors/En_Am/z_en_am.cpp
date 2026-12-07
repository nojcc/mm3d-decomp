/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Am/z_en_am.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d, func_808B0640's timer of
 * 60 (40 in mm). func_808B0358, which
 * MM3D calls out of line from func_808B066C, is in z_en_am_2.cpp. */
#include "game/actors/En_Am/z_en_am.h"

extern "C" {

void func_808B0508(EnAm* self, PlayState* play) {
    func_808B0208(self, play);
    if (!(self->actor.bgCheckFlags & BGCHECKFLAG_GROUND)) {
        Math_StepToF(&self->actor.world.pos.x, self->actor.home.pos.x, 2.0f);
        Math_StepToF(&self->actor.world.pos.z, self->actor.home.pos.z, 2.0f);
    }
    if (self->actor.home.rot.y == self->actor.world.rot.y) {
        func_808AFF9C(self);
    }
}

void func_808B066C(EnAm* self, PlayState* play) {
    if (self->explodeTimer != 0) {
        self->explodeTimer--;
    } else {
        self->armosYaw = self->actor.yawTowardsPlayer;
        func_808B0208(self, play);
        if (self->armosYaw == self->actor.shape.rot.y) {
            Actor_PlaySfx(&self->actor, NA_SE_EN_AMOS_VOICE);
            func_808B0358(self);
        }
    }
}
static void func_808B0640(EnAm* self) {
    self->explodeTimer = 60;
    self->actor.world.rot.y = self->actor.shape.rot.y;
    self->speed = 0.0f;
    self->actionFunc = func_808B066C;
}

static void func_808B0460(EnAm* self) {
    self->actor.world.rot.y = self->actor.shape.rot.y;
    self->speed = 0.0f;
    self->armosYaw = FUN_004e81c4(&self->actor, &self->actor.home.pos);
    self->actionFunc = func_808B04A8;
}

void func_808B03C0(EnAm* self, PlayState* play) {
    self->armosYaw = self->actor.yawTowardsPlayer;
    func_808B0208(self, play);
    if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND_TOUCH) {
        self->explodeTimer--;
    }
    if (self->explodeTimer == 0) {
        func_808B0640(self);
    } else if ((self->returnHomeTimer == 0) || FUN_00503b04(&self->actor, &self->actor.home.pos) > 240.0f) {
        func_808B0460(self);
    }
}
}
