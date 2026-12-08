/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Sb/z_en_sb.c:
 * EnSb_Open, EnSb_WaitOpen and EnSb_Bounce, which MM3D has call EnSb_SetupWaitClosed and EnSb_SetupLunge
 * (z_en_sb.cpp) out of line; in one unit with them, armcc inlines them. Bodies as mm's but for `this`, which is `self`
 * in C++ as in zeldaret/oot3d, and MM3D's:
 * - EnSb_Open and EnSb_Bounce check the animation's end with FUN_0022dc60(skel, endFrame, 2.0f / 3), MM3D's
 *   Animation_OnFrame, where mm compares curFrame with endFrame (EnSb_Open no longer reads curFrame); the last frame
 *   comes from FUN_00240c08, which takes the skeleton, and the animations are indices (SB_ANIM_*).
 * - EnSb_Open sets vulnerableTimer to 30 (mm's 20, x1.5 for 30 fps).
 * - EnSb_SetupWaitOpen and EnSb_SpawnBubbles are static (MM3D inlines them); EnSb_SetupWaitOpen's Animation_Change
 *   (FUN_0046bf8c) passes morphFrames -0.0f (mm's 0.0f).
 */
#include "game/actors/En_Sb/z_en_sb.h"

extern "C" {

static void EnSb_SpawnBubbles(PlayState* play, EnSb* self) {
    s32 bubbleCount;

    if (self->actor.depthInWater > 0.0f) {
        for (bubbleCount = 0; bubbleCount < 10; bubbleCount++) {
            EffectSsBubble_Spawn(play, &self->actor.world.pos, 10.0f, 10.0f, 30.0f, 0.25f);
        }
    }
}

static void EnSb_SetupWaitOpen(EnSb* self) {
    FUN_0046bf8c(&self->skelAnime, SB_ANIM_WAIT_OPEN, 1.0f, 0, FUN_00240c08(&self->skelAnime, SB_ANIM_WAIT_OPEN),
                 ANIMMODE_LOOP, -0.0f);
    self->state = SHELLBLADE_WAIT_OPEN;
    self->actionFunc = EnSb_WaitOpen;
}

void EnSb_Open(EnSb* self, PlayState* play) {
    f32 endFrame = FUN_00240c08(&self->skelAnime, SB_ANIM_OPEN);

    if (FUN_0022dc60(&self->skelAnime, endFrame, 2.0f / 3)) {
        self->vulnerableTimer = 30;
        EnSb_SetupWaitOpen(self);
    } else {
        Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 0xA, 0x7D0, 0);
        if ((self->actor.xzDistToPlayer > 240.0f) || (self->actor.xzDistToPlayer <= 40.0f)) {
            self->vulnerableTimer = 0;
            EnSb_SetupWaitClosed(self);
        }
    }
}

void EnSb_WaitOpen(EnSb* self, PlayState* play) {
    Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 0xA, 0x7D0, 0);
    if ((self->actor.xzDistToPlayer > 240.0f) || (self->actor.xzDistToPlayer <= 40.0f)) {
        self->vulnerableTimer = 0;
        EnSb_SetupWaitClosed(self);
    }
    if (self->vulnerableTimer > 0) {
        self->vulnerableTimer--;
    } else {
        self->vulnerableTimer = 0;
        self->attackTimer = 0;
        self->yawAngle = self->actor.yawTowardsPlayer;
        self->actionFunc = EnSb_TurnAround;
    }
}

void EnSb_Bounce(EnSb* self, PlayState* play) {
    f32 endFrame = FUN_00240c08(&self->skelAnime, SB_ANIM_BOUNCE);

    Math_StepToF(&self->actor.speed, 0.0f, 0.2f);
    if (FUN_0022dc60(&self->skelAnime, endFrame, 2.0f / 3)) {
        if (self->bounceCounter != 0) {
            self->bounceCounter--;
            self->attackTimer = 1;
            if (self->actor.depthInWater > 0.0f) {
                self->actor.velocity.y = 3.0f;
                self->actor.speed = 5.0f;
                self->actor.gravity = -0.35f;
            } else {
                self->actor.velocity.y = 2.0f;
                self->actor.speed = 6.0f;
                self->actor.gravity = -2.0f;
            }
            EnSb_SpawnBubbles(play, self);
            EnSb_SetupLunge(self);
        } else if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
            self->actor.bgCheckFlags &= ~BGCHECKFLAG_GROUND_TOUCH;
            self->actor.speed = 0.0f;
            self->attackTimer = 1;
            EnSb_SetupWaitClosed(self);
        }
    }
}
}
