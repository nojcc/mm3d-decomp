/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Az/z_en_az.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d. func_80A94A30 and
 * func_80A94A64 are static: MM3D inlines them and has no copy of its own.
 * func_80A95CEC sets the draw function before the yaws, and inlines func_80A97C0C as the action store. */
#include "game/actors/En_Az/z_en_az.h"

extern "C" {

static void func_80A94A30(EnAz* self) {
    self->actor.velocity.y += self->actor.gravity;
    if (self->actor.velocity.y < self->actor.terminalVelocity) {
        self->actor.velocity.y = self->actor.terminalVelocity;
    }
}

static void func_80A94A64(EnAz* self) {
    func_80A94A30(self);
    Actor_UpdatePos(&self->actor);
}

s32 func_80A94A90(PlayState* play, ActorPathing* actorPathing) {
    func_80A94A64((EnAz*)actorPathing->actor);
    return false;
}

void func_80A95CEC(EnAz* self, PlayState* play) {
    if (self->unk_374 & 0x8000) {
        if (!(self->actor.bgCheckFlags & BGCHECKFLAG_GROUND)) {
            self->actor.draw = EnAz_Draw;
            self->actor.world.rot.y = self->actor.yawTowardsPlayer;
            self->actor.shape.rot.y = self->actor.yawTowardsPlayer;
            Actor_MoveWithGravity(&self->actor);
            Actor_PlaySfx_Flagged(&self->actor, NA_SE_EV_HONEYCOMB_FALL);
        } else {
            if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND_TOUCH) {
                Actor_PlaySfx(&self->actor, NA_SE_EN_GERUDOFT_DOWN);
            }
            if (SubS_StartCutscene(&self->actor, CS_ID_GLOBAL_TALK, self->csId, SUBS_CUTSCENE_NORMAL)) {
                self->actionFunc = func_80A97C4C;
            }
        }
    }
}
}
