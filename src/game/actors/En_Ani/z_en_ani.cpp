/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Ani/z_en_ani.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's animation, an index
 * through mm's Animation_Change (FUN_0046bf8c), and Animation_GetLastFrame, which takes the skeleton too
 * (FUN_00240c08).
 * EnAni_LoseBalance sets velocity.y first (mm sets it after terminalVelocity and gravity), and for 30 frames a
 * second its terminalVelocity is -13.333333f (mm's -20.0f) and its velocity.z -2.6666667f (mm's -4.0f); gravity
 * stays -5.0f.
 */
#include "game/actors/En_Ani/z_en_ani.h"

extern "C" {

#ifdef NON_MATCHING
// 4 words off: the flags are cleared through r1 rather than r0, and &skelAnime is formed after the action is set. MM3D
// stops the apprentice before it clears the flag.
void EnAni_FallToGround(EnAni* self, PlayState* play) {
    s32 pad;
    s16 quakeIndex;

    if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
        self->actor.velocity.x = 0.0f;
        self->actor.velocity.z = 0.0f;
        self->actor.flags &= ~ACTOR_FLAG_UPDATE_CULLING_DISABLED;
        self->actionFunc = EnAni_LandOnFoot;
        // the animation gets cut short, (first 16 frames only) only the landing part is seen
        FUN_0046bf8c(&self->skelAnime, ANI_ANIM_LANDING_THEN_STANDING_UP, 1.0f, 0.0f, 16.0f, ANIMMODE_ONCE, 0.0f);
        self->stateFlags |= ANI_STATE_WRITHING;

        quakeIndex = Quake_Request(play->cameraPtrs[CAM_ID_MAIN], QUAKE_TYPE_3);
        Quake_SetSpeed(quakeIndex, 27000);
        Quake_SetPerturbations(quakeIndex, 7, 0, 0, 0);
        Quake_SetDuration(quakeIndex, 20);

        Actor_PlaySfx(&self->actor, NA_SE_IT_HAMMER_HIT);
    }

    Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 0x2, 0x7D0, 0x100);
    self->actor.world.rot.y = self->actor.shape.rot.y;
}
#endif

void EnAni_FallOverInPain(EnAni* self, PlayState* play) {
    if (FUN_004cfab0(&self->skelAnime)) {
        self->blinkFunc = EnAni_WaitForEyeOpen;
        self->actionFunc = EnAni_IdleInPain;
        FUN_0046bf8c(&self->skelAnime, ANI_ANIM_HOLDING_FOOT_WRITHING_IN_PAIN, 1.0f, 0.0f,
                     FUN_00240c08(&self->skelAnime, ANI_ANIM_HOLDING_FOOT_WRITHING_IN_PAIN), ANIMMODE_LOOP, 0.0f);
    }
}

void EnAni_LoseBalance(EnAni* self, PlayState* play) {
    s32 pad;

    if (FUN_004cfab0(&self->skelAnime)) {
        self->actor.velocity.y = 0.0f;
        self->actor.terminalVelocity = -13.333333f;
        self->actor.gravity = -5.0f;
        self->actor.velocity.z = -2.6666667f;
        // frame count : 0.0f, only first frame, rest is handled in next action func
        FUN_0046bf8c(&self->skelAnime, ANI_ANIM_LANDING_THEN_STANDING_UP, 0.0f, 0.0f, 0.0f, ANIMMODE_ONCE, 5.0f);
        self->actionFunc = EnAni_FallToGround;
        SET_EVENTINF(EVENTINF_14);
    }
}
}
