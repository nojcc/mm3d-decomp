/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Kaizoku/z_en_kaizoku.c.
 * EnKaizoku_SpinDodge, in its own unit so the matched functions in the other units stay as they are. `this` is `self`.
 * MM3D's:
 * - It does not set the play speed, and it reads the frame and the speed through the skeleton's object at +0x3C.
 * - The breath sounds every 143 frames (mm tests gameplayFrames & 0x5F), and the footstep frames are 2 and 8 to 9 where
 *   mm has 1 and 5 to 6. */
#include "game/actors/En_Kaizoku/z_en_kaizoku.h"

extern "C" {

void EnKaizoku_SpinDodge(EnKaizoku* self, PlayState* play) {
    s16 wallAngle;
    s32 beforeCurFrame;
    s32 afterCurFrame;

    self->actor.world.rot.y = self->actor.yawTowardsPlayer + 0x3A98;
    if ((self->actor.bgCheckFlags & BGCHECKFLAG_WALL) ||
        !Actor_TestFloorInDirection(&self->actor, play, self->actor.speed, self->actor.shape.rot.y + 0x4000)) {
        if (self->actor.bgCheckFlags & BGCHECKFLAG_WALL) {
            if (self->actor.speed >= 0.0f) {
                wallAngle = self->actor.shape.rot.y + 0x4000;
            } else {
                wallAngle = self->actor.shape.rot.y - 0x4000;
            }
            wallAngle = self->actor.wallYaw - wallAngle;
        } else {
            self->actor.speed *= -0.8f;
            wallAngle = 0;
        }

        if (ABS_ALT(wallAngle) > 0x4000) {
            EnKaizoku_SetupJump(self);
            return;
        }
    }

    if (self->actor.xzDistToPlayer <= 65.0f) {
        Math_ApproachF(&self->circlingRate, -4.0f, 1.0f, 1.5f);
    } else if (self->actor.xzDistToPlayer > 40.0f) {
        Math_ApproachF(&self->circlingRate, 4.0f, 1.0f, 1.5f);
    } else {
        Math_ApproachZeroF(&self->circlingRate, 1.0f, 6.65f);
    }

    if (self->circlingRate != 0.0f) {
        self->actor.world.pos.x += Math_SinS(self->actor.yawTowardsPlayer) * self->circlingRate;
        self->actor.world.pos.z += Math_CosS(self->actor.yawTowardsPlayer) * self->circlingRate;
    }

    SkelAnimeUnk3C& anim = self->skelAnime.unk_3C;
    beforeCurFrame = anim.GetCurFrame() - anim.GetPlaySpeed();
    afterCurFrame = anim.GetCurFrame() + anim.GetPlaySpeed();
    if ((anim.GetCurFrame() != 0.0f) &&
        (((beforeCurFrame < 0) && (afterCurFrame >= 2)) || ((beforeCurFrame < 8) && (afterCurFrame >= 9)))) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_GERUDOFT_WALK);
    }

    if (play->gameplayFrames % 143 == 0) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_PIRATE_BREATH);
    }

    if (self->combatTimer == 0) {
        self->actor.shape.rot.y = self->actor.yawTowardsPlayer;
        if (!EnKaizoku_DodgeRanged(self, play)) {
            if (self->actor.xzDistToPlayer <= 70.0f) {
                EnKaizoku_SetupSlash(self);
            } else {
                EnKaizoku_SetupRollBack(self);
            }
        }
    } else if (self->actor.speed >= 0.0f) {
        self->actor.shape.rot.y += 0x4000;
    } else {
        self->actor.shape.rot.y -= 0x4000;
    }
}
}
