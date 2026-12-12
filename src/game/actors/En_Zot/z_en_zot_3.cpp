/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Zot/z_en_zot.c.
 * EnZot_Update, with func_80B96DF0 inlined. Function bodies as mm's but for `this`, which is `self` in C++
 * as in zeldaret/oot3d, and MM3D's: the skeleton update is FUN_004cfab0, the oc set is FUN_002130a4, the
 * blink refill is FUN_001f7488, and actor.flags gains ACTOR_FLAG_ATTENTION_ENABLED. Actor_TrackPlayer takes
 * the focus position as Vec3fArg. */
#include "game/actors/En_Zot/z_en_zot.h"

extern "C" {

#ifdef NON_MATCHING
// 31 off, one word short (132 vs 133). self is copied into r7 for the inlined facing test; the game keeps
// the head and torso bases in r8 and r9. Vec3fArg's copy matches the game's ldr/str of focus.pos.
static s32 func_80B96DF0(EnZot* self, PlayState* play) {
    if (Player_IsFacingActor(&self->actor, 0x3000, play) && Actor_IsFacingPlayer(&self->actor, 0x3000) &&
        (self->actor.xzDistToPlayer < 100.0f)) {
        return true;
    }
    return false;
}

void EnZot_Update(Actor* thisx, PlayState* play) {
    s32 pad;
    EnZot* self = (EnZot*)thisx;

    Actor_MoveWithGravity(&self->actor);
    Collider_UpdateCylinder(&self->actor, &self->collider);
    FUN_002130a4(play, &play->colChkCtx, &self->collider.base);
    Actor_UpdateBgCheckInfo(play, &self->actor, 30.0f, 15.0f, 30.0f, UPDBGCHECKINFO_FLAG_1 | UPDBGCHECKINFO_FLAG_4);

    self->unk_D84 &= ~0x40;
    if (FUN_004cfab0(&self->skelAnime) && (self->animIndex != ENZOT_ANIM_0)) {
        self->unk_D84 |= 0x40;
    }
    self->actor.flags |= ACTOR_FLAG_ATTENTION_ENABLED;

    self->actionFunc(self, play);
    if (!(self->unk_D84 & 8)) {
        if (!(self->unk_D84 & 4) && func_80B96DF0(self, play)) {
            Actor_TrackPlayer(play, &self->actor, &self->headRot, &self->torsoRot, self->actor.focus.pos);
        } else {
            Math_SmoothStepToS(&self->headRot.x, 0, 6, 0x1838, 0x64);
            Math_SmoothStepToS(&self->headRot.y, 0, 6, 0x1838, 0x64);
            Math_SmoothStepToS(&self->torsoRot.x, 0, 6, 0x1838, 0x64);
            Math_SmoothStepToS(&self->torsoRot.y, 0, 6, 0x1838, 0x64);
        }
    }

    if (DECR(self->unk_D7A) == 0) {
        self->unk_D7A = FUN_001f7488(60, 60);
    }

    self->unk_D78 = self->unk_D7A;
    if (self->unk_D78 >= 3) {
        self->unk_D78 = 0;
    }
}
#endif
}
