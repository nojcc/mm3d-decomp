/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Sth/z_en_sth.c.
 * EnSth_Update, with EnSth_CanSpeakToPlayer inlined. Function bodies as mm's but for `this`, which is
 * `self` in C++ as in zeldaret/oot3d, and MM3D's prelude: a nonzero xz velocity sets gravity to -1, the
 * background check runs only while some velocity component is nonzero, and landing with no xz velocity
 * clears gravity and velocity.y. The oc set is FUN_002130a4. Actor_TrackPlayer takes the focus position
 * as Vec3fArg. */
#include "game/actors/En_Sth/z_en_sth.h"

extern "C" {

#ifdef NON_MATCHING
// 33 off, two words short (121 vs 123). The velocity prelude and the facing tests match. Left: the zero for the
// torso lives in r6 here and in r7 in the game, the frame is 32 bytes against the game's 28, and self is not
// kept in r6 for Actor_IsFacingPlayer.
static s32 EnSth_CanSpeakToPlayer(EnSth* self, PlayState* play) {
    if ((self->actor.xzDistToPlayer < 100.0f) && Player_IsFacingActor(&self->actor, 0x3000, play) &&
        Actor_IsFacingPlayer(&self->actor, 0x2000)) {
        return true;
    } else {
        return false;
    }
}

void EnSth_Update(Actor* thisx, PlayState* play) {
    s32 pad;
    EnSth* self = (EnSth*)thisx;

    if ((self->actor.velocity.x != 0.0f) || (self->actor.velocity.z != 0.0f)) {
        self->actor.gravity = -1.0f;
    }
    Actor_MoveWithGravity(&self->actor);
    Collider_UpdateCylinder(&self->actor, &self->collider);
    FUN_002130a4(play, &play->colChkCtx, &self->collider.base);
    if ((self->actor.velocity.x != 0.0f) || (self->actor.velocity.y != 0.0f) || (self->actor.velocity.z != 0.0f)) {
        Actor_UpdateBgCheckInfo(play, &self->actor, 0.0f, 0.0f, 0.0f, UPDBGCHECKINFO_FLAG_4);
        if ((self->actor.velocity.x == 0.0f) && (self->actor.velocity.z == 0.0f) &&
            (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND)) {
            self->actor.gravity = 0.0f;
            self->actor.velocity.y = 0.0f;
        }
    }

    self->actionFunc(self, play);

    if (EnSth_CanSpeakToPlayer(self, play) && !(self->sthFlags & STH_FLAG_DISABLE_HEAD_TRACK) &&
        (self->animIndex != STH_ANIM_LOOK_AROUND)) {
        Vec3s torsoRot;

        torsoRot.x = torsoRot.y = torsoRot.z = 0;

        Actor_TrackPlayer(play, &self->actor, &self->headRot, &torsoRot, self->actor.focus.pos);
    } else {
        Math_SmoothStepToS(&self->headRot.x, 0, 6, 0x1838, 0x64);
        Math_SmoothStepToS(&self->headRot.y, 0, 6, 0x1838, 0x64);
    }
}
#endif
}
