/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Ani/z_en_ani.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's animation, an index
 * through mm's Animation_Change (FUN_0046bf8c), and Animation_GetLastFrame, which takes the skeleton too
 * (FUN_00240c08).
 * EnAni_LoseBalance sets velocity.y first (mm sets it after terminalVelocity and gravity), and for 30 frames a
 * second its terminalVelocity is -13.333333f (mm's -20.0f) and its velocity.z -2.6666667f (mm's -4.0f); gravity
 * stays -5.0f.
 * EnAni_Init builds the skeleton from the object's archive (Actor_GetObjectZARInfo, ZARInfo_GetCMBByIndex and
 * FUN_004c3b88; the archive is kept at 0x2A8) where mm calls SkelAnime_InitFlex, plays the animation with
 * FUN_0050f550 (mm's Animation_PlayOnce), sets up the face animations at 0x950 and sets bit 3 of the actor's
 * unk_020[0]; it sets the culling flag, and standing its velocity.y, terminalVelocity and gravity, and standing falls
 * at -16.666666f (mm's -25.0f, for 30 frames a second). EnAni_DefaultBlink's new blink is FUN_001f7488, the
 * frame-scaled Rand_S16Offset.
 * FUN_0057c1b0 (0x57C1B0, mm's EnAni_IdleStanding) updates the skeleton with FUN_004cfab0, MM3D's SkelAnime_Update
 * copy.
 */
#include "game/actors/En_Ani/z_en_ani.h"

extern "C" {

#ifdef NON_MATCHING
// 10 words off. It matches with thisx and self mixed, which is steering (CONTRIBUTING section 6).
void EnAni_Init(Actor* thisx, PlayState* play) {
    s32 pad;
    EnAni* self = (EnAni*)thisx;

    Actor_ProcessInitChain(&self->actor, sEnAniInitChain);
    ActorShape_Init(&self->actor.shape, 0.0f, ActorShadow_DrawCircle, 24.0f);
    self->zarInfo = Actor_GetObjectZARInfo(&self->actor, play);
    FUN_004c3b88(self->zarInfo, play, &self->skelAnime, ZARInfo_GetCMBByIndex(self->zarInfo, 0, 1), self->actor.unk_17C,
                 ANI_ANIM_STANDING_NORMAL, self->jointTable, self->morphTable, ANI_LIMB_MAX);
    FUN_0050f550(&self->skelAnime, ANI_ANIM_STANDING_NORMAL);
    SkelAnime_SetFaceAnimations(self->faceAnims, &self->skelAnime, 0, -1, -1);
    self->actor.unk_020[0] |= 8;
    Collider_InitAndSetCylinder(play, &self->collider1, &self->actor, &sEnAniCylinderInit);
    Collider_InitAndSetCylinder(play, &self->collider2, &self->actor, &sEnAniCylinderInit);
    Collider_UpdateCylinder(&self->actor, &self->collider2);
    self->actor.colChkInfo.mass = MASS_IMMOVABLE;
    self->stateFlags = ANI_STATE_STANDING;
    self->unk2EE = 0;
    self->treeReachTimer = 0;
    self->blinkFunc = EnAni_DefaultBlink;

    if (ANI_GET_TYPE(thisx) == ANI_TYPE_TREE_HANGING) {
        FUN_0046bf8c(&self->skelAnime, ANI_ANIM_TREE_HANGING, 1.0f, 0.0f,
                     FUN_00240c08(&self->skelAnime, ANI_ANIM_TREE_HANGING), ANIMMODE_ONCE, 0.0f);
        self->actionFunc = EnAni_HangInTree;
        self->actor.velocity.y = 0.0f;
        self->actor.terminalVelocity = 0.0f;
        self->actor.gravity = 0.0f;
        self->actor.flags |= ACTOR_FLAG_UPDATE_CULLING_DISABLED;
        self->stateFlags |= ANI_STATE_CLIMBING;
        CLEAR_EVENTINF(EVENTINF_14);
    } else { // ANI_TYPE_STANDING
        // ( unused code )
        // for some reason standing he has a large collider
        // possibly he was meant to be a blocking npc like bomber
        self->collider2.dim.radius = 60;
        self->actionFunc = FUN_0057c1b0;
        self->actor.velocity.y = -16.666666f;
        self->actor.terminalVelocity = -16.666666f;
        self->actor.gravity = -5.0f;
    }
}
#endif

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

void FUN_0057c1b0(EnAni* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
}

void EnAni_FallOverInPain(EnAni* self, PlayState* play) {
    if (FUN_004cfab0(&self->skelAnime)) {
        self->blinkFunc = EnAni_WaitForEyeOpen;
        self->actionFunc = EnAni_IdleInPain;
        FUN_0046bf8c(&self->skelAnime, ANI_ANIM_HOLDING_FOOT_WRITHING_IN_PAIN, 1.0f, 0.0f,
                     FUN_00240c08(&self->skelAnime, ANI_ANIM_HOLDING_FOOT_WRITHING_IN_PAIN), ANIMMODE_LOOP, 0.0f);
    }
}

void EnAni_LandOnFoot(EnAni* self, PlayState* play) {
    if (FUN_004cfab0(&self->skelAnime)) {
        self->actionFunc = EnAni_FallOverInPain;
        FUN_0046bf8c(&self->skelAnime, ANI_ANIM_FALL_OVER_HOLDING_FOOT, 1.0f, 0.0f,
                     FUN_00240c08(&self->skelAnime, ANI_ANIM_FALL_OVER_HOLDING_FOOT), ANIMMODE_ONCE, 0.0f);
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

void EnAni_DefaultBlink(EnAni* self) {
    if (DECR(self->blinkTimer) == 0) {
        self->blinkTimer = FUN_001f7488(60, 60);
    }
    self->eyeState = self->blinkTimer;
    if (self->eyeState >= 3) {
        self->eyeState = 0;
    }
}
}
