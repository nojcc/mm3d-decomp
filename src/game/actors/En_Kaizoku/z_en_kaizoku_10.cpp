/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Kaizoku/z_en_kaizoku.c.
 * EnKaizoku_Circle, in its own unit so the matched functions in the other units stay as they are. `this` is `self`.
 * MM3D's:
 * - It reads the frame and the speed through the skeleton's object at +0x3C.
 * - The breath sounds every 143 frames (mm tests gameplayFrames & 0x5F), and the footstep frames are 2 and 8 to 9
 *   where mm has 1 and 5 to 6.
 * - EnKaizoku_SetupSlashInline is mm's EnKaizoku_SetupSlash, inlined here; the game also has it out of line
 *   (0x2FF6E8). It clears the speed before spinAttackState and stops the breath sound at world.pos, where mm has
 *   projectedPos. */
#include "game/actors/En_Kaizoku/z_en_kaizoku.h"

extern "C" {

static void EnKaizoku_SetupSlashInline(EnKaizoku* self) {
    EnKaizoku_ChangeAnim(self, KAIZOKU_ANIM_SLASH_ATTCK);
    self->swordCollider.base.atFlags &= ~AT_BOUNCED;
    self->actor.speed = 0.0f;
    self->spinAttackState = 0;
    AudioSfx_StopByPosAndId(&self->actor.world.pos, NA_SE_EN_PIRATE_BREATH);
    self->action = KAIZOKU_ACTION_SLASH;
    self->actionFunc = EnKaizoku_Slash;
}

void EnKaizoku_Circle(EnKaizoku* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    s16 angleBehindPlayer;
    s32 beforeCurFrame;
    s32 afterCurFrame;
    s16 yaw;

    Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 1, 0xFA0, 1);
    if (!EnKaizoku_DodgeRanged(self, play) && !EnKaizoku_ReactToPlayer(self, play, false)) {
        self->actor.world.rot.y = self->actor.shape.rot.y + 0x4000;
        angleBehindPlayer = player->actor.shape.rot.y + 0x8000;
        if (Math_SinS(angleBehindPlayer - self->actor.shape.rot.y) >= 0.0f) {
            self->actor.speed -= 0.25f;
            if (self->actor.speed < -8.0f) {
                self->actor.speed = -8.0f;
            }
        } else if (Math_SinS(angleBehindPlayer - self->actor.shape.rot.y) < 0.0f) {
            self->actor.speed += 0.25f;
            if (self->actor.speed > 8.0f) {
                self->actor.speed = 8.0f;
            }
        }

        if ((self->actor.bgCheckFlags & BGCHECKFLAG_WALL) ||
            !Actor_TestFloorInDirection(&self->actor, play, self->actor.speed, self->actor.shape.rot.y + 0x4000)) {
            if (self->actor.bgCheckFlags & BGCHECKFLAG_WALL) {
                if (self->actor.speed >= 0.0f) {
                    yaw = self->actor.shape.rot.y + 0x4000;
                } else {
                    yaw = self->actor.shape.rot.y - 0x4000;
                }
                yaw = self->actor.wallYaw - yaw;
            } else {
                self->actor.speed *= -0.8f;
                yaw = 0;
            }

            if (ABS_ALT(yaw) > 0x4000) {
                self->actor.speed *= -0.8f;
                if (self->actor.speed < 0.0f) {
                    self->actor.speed -= 0.5f;
                } else {
                    self->actor.speed += 0.5f;
                }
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
            self->actor.world.pos.x += Math_SinS(self->actor.shape.rot.y) * self->circlingRate;
            self->actor.world.pos.z += Math_CosS(self->actor.shape.rot.y) * self->circlingRate;
        }

        SkelAnimeUnk3C& anim = self->skelAnime.unk_3C;
        beforeCurFrame = anim.GetCurFrame() - anim.GetPlaySpeed();
        afterCurFrame = anim.GetCurFrame() + anim.GetPlaySpeed();
        if (anim.GetCurFrame() != 0.0f) {
            if (((beforeCurFrame < 0) && (afterCurFrame >= 2)) || ((beforeCurFrame < 8) && (afterCurFrame >= 9))) {
                Actor_PlaySfx(&self->actor, NA_SE_EN_GERUDOFT_WALK);
            }
        }

        if (play->gameplayFrames % 143 == 0) {
            Actor_PlaySfx(&self->actor, NA_SE_EN_PIRATE_BREATH);
        }

        if (self->actor.xzDistToPlayer <= 65.0f) {
            EnKaizoku_SetupSlashInline(self);
        } else if (self->combatTimer == 0) {
            if (Actor_OtherIsTargeted(play, &self->actor) && (Rand_ZeroOne() > 0.5f)) {
                EnKaizoku_SetupRollBack(self);
            } else {
                EnKaizoku_SetupReady(self);
            }
        }
    }
}
}
