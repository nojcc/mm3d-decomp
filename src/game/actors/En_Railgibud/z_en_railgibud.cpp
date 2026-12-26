/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Railgibud/z_en_railgibud.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: in mm's
 * EnRailgibud_GrabFail (FUN_0045d990: the game has two copies of its code) the speed recovers by 0.1f a frame (mm's
 * 0.15f, scaled to 30 frames a second), and Animation_OnFrame is FUN_004cfac0(skel, endFrame, 2/3);
 * EnRailgibud_SetupTurnAwayAndShakeHead also clears skelAnime.unk_89 after the timer and changes the animation with the
 * second copy of Actor_ChangeAnimationByInfo. The setup is static (MM3D inlines it). The copy is EnRailgibud's by its
 * layout: headRot sits 0x12 before the timer, as in mm's EnRailgibud (EnTalkGibud's is 0xC).
 * EnRailgibud_SetupAttemptPlayerFreeze clears skelAnime.unk_89 too. */
#include "game/actors/En_Railgibud/z_en_railgibud.h"

extern "C" {

static void EnRailgibud_SetupTurnAwayAndShakeHead(EnRailgibud* self) {
    self->headShakeTimer = 0;
    self->skelAnime.unk_89 = 0;
    Actor_ChangeAnimationByInfo2(&self->skelAnime, sEnRailgibudAnimationInfo, EN_RAILGIBUD_ANIM_WALK);
    self->actionFunc = EnRailgibud_TurnAwayAndShakeHead;
}

void FUN_0045d990(EnRailgibud* self, PlayState* play) {
    if (self->actor.speed < 0.0f) {
        self->actor.speed += 0.1f;
    }

    self->actor.world.rot.y = self->actor.yawTowardsPlayer;
    Math_SmoothStepToS(&self->headRot.y, 0, 1, 0x12C, 0);
    Math_SmoothStepToS(&self->torsoRot.y, 0, 1, 0x12C, 0);
    if (FUN_004cfac0(&self->skelAnime, self->skelAnime.unk_3C.endFrame, 2.0f / 3)) {
        self->actor.world.rot.y = self->actor.shape.rot.y;
        EnRailgibud_SetupTurnAwayAndShakeHead(self);
    }
}

#ifdef NON_MATCHING
// EnRailgibud_WalkInCircles, with EnRailgibud_SetupAttemptPlayerFreeze inlined: 54 words off. The game copies home =
// world as four words and two halfwords (padding too) where armcc uses one LDM/STM (pos and rot copied apart, and
// CopyF32, tried), and keeps the path point in r6 and play in r5 (armcc r7, r6).
static void EnRailgibud_SetupAttemptPlayerFreeze(EnRailgibud* self) {
    self->skelAnime.unk_89 = 0;
    Actor_ChangeAnimationByInfo2(&self->skelAnime, sEnRailgibudAnimationInfo, EN_RAILGIBUD_ANIM_IDLE);
    self->actionFunc = EnRailgibud_AttemptPlayerFreeze;
}

void EnRailgibud_WalkInCircles(EnRailgibud* self, PlayState* play) {
    Vec3f targetPos;
    s32 pad;
    s16 yRotation;

    targetPos.x = self->pathPoints[self->currentPoint].x;
    targetPos.y = self->pathPoints[self->currentPoint].y;
    targetPos.z = self->pathPoints[self->currentPoint].z;

    if ((self->actor.xzDistToPlayer <= 100.0f) && FUN_004e04f4(play) && (Player_GetMask(play) != PLAYER_MASK_GIBDO)) {
        self->actor.home = self->actor.world;
        EnRailgibud_SetupAttemptPlayerFreeze(self);
    }

    Math_SmoothStepToS(&self->headRot.y, 0, 1, 0x64, 0);
    Math_SmoothStepToS(&self->torsoRot.y, 0, 1, 0x64, 0);

    if (self->actor.parent == NULL) {
        if (!self->shouldWalkForward) {
            return;
        }
    } else {
        EnRailgibud* parent = (EnRailgibud*)self->actor.parent;

        if (!parent->shouldWalkForward) {
            return;
        }
    }

    yRotation = Math_Vec3f_Yaw(&self->actor.world.pos, &targetPos);
    if (Math_Vec3f_DistXZ(&self->actor.world.pos, &targetPos) > 60.0f) {
        Math_SmoothStepToS(&self->actor.world.rot.y, yRotation, 1, 0x190, 0xA);
        self->actor.shape.rot.y = self->actor.world.rot.y;
    } else if (self->currentPoint < (self->pathCount - 1)) {
        self->currentPoint++;
    } else {
        self->currentPoint = 0;
    }

    Actor_MoveWithGravity(&self->actor);
}
#endif
}
