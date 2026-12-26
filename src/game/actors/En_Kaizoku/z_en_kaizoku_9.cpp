/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Kaizoku/z_en_kaizoku.c.
 * EnKaizoku_Advance, in its own unit so the matched functions in the other units stay as they are. `this` is
 * `self`.
 * MM3D's:
 * - It does not set the play speed, and it reads the frame and the speed through the skeleton's object at +0x3C.
 * - The breath sounds every 143 frames (mm tests gameplayFrames & 0x5F), and the footstep frames are 2 and 6 to 8
 *   where mm has 1 and 4 to 5.
 * - EnKaizoku_SetupSlashInline is mm's EnKaizoku_SetupSlash, inlined here; the game also has it out of line
 *   (0x2FF6E8). It clears the speed before spinAttackState and stops the breath sound at world.pos, where mm has
 *   projectedPos.
 * - EnKaizoku_SetupRollForward and EnKaizoku_SetupSpinAttack are static: MM3D inlines them. The second clears the
 *   speed before spinAttackState. */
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

static void EnKaizoku_SetupRollForward(EnKaizoku* self) {
    EnKaizoku_ChangeAnim(self, KAIZOKU_ANIM_FLIP);
    self->combatTimer = 0;
    self->actor.speed = 10.0f;
    self->actor.world.rot.y = self->actor.shape.rot.y = self->actor.yawTowardsPlayer;
    Actor_PlaySfx(&self->actor, NA_SE_EN_TEKU_JUMP);
    self->action = KAIZOKU_ACTION_ROLL_FORWARD;
    self->actionFunc = EnKaizoku_RollForward;
}

static void EnKaizoku_SetupSpinAttack(EnKaizoku* self) {
    EnKaizoku_ChangeAnim(self, KAIZOKU_ANIM_SPIN_ATTACK);
    self->swordCollider.base.atFlags &= ~(AT_BOUNCED | AT_HIT);
    self->actor.speed = 0.0f;
    self->spinAttackState = 0;
    self->action = KAIZOKU_ACTION_SPIN_ATTACK;
    self->actionFunc = EnKaizoku_SpinAttack;
}

void EnKaizoku_Advance(EnKaizoku* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    s32 beforeCurFrame;
    s32 afterCurFrame;
    s16 yawDiff;

    if (!EnKaizoku_DodgeRanged(self, play)) {
        Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 1, 0x2EE, 0);
        self->actor.world.rot.y = self->actor.shape.rot.y;
        if (self->actor.xzDistToPlayer <= 40.0f) {
            Math_ApproachF(&self->actor.speed, -8.0f, 1.0f, 1.5f);
        } else if (self->actor.xzDistToPlayer > 55.0f) {
            Math_ApproachF(&self->actor.speed, 8.0f, 1.0f, 1.5f);
        } else {
            Math_ApproachZeroF(&self->actor.speed, 2.0f, 6.65f);
        }

        yawDiff = ABS_ALT(player->actor.shape.rot.y - self->actor.shape.rot.y);
        if ((self->actor.xzDistToPlayer < 150.0f) && (player->meleeWeaponState != 0) && (yawDiff >= 0x2000)) {
            self->actor.shape.rot.y = self->actor.world.rot.y = self->actor.yawTowardsPlayer;
            if (Rand_ZeroOne() > 0.7f) {
                EnKaizoku_SetupCircle(self);
                return;
            }
        }

        SkelAnimeUnk3C& anim = self->skelAnime.unk_3C;
        beforeCurFrame = anim.GetCurFrame() - anim.GetPlaySpeed();
        afterCurFrame = anim.GetCurFrame() + anim.GetPlaySpeed();
        if (!Actor_IsFacingPlayer(&self->actor, 0x11C7)) {
            if (Rand_ZeroOne() > 0.5f) {
                EnKaizoku_SetupCircle(self);
            } else {
                EnKaizoku_SetupReady(self);
            }
        } else if (self->actor.xzDistToPlayer < 90.0f) {
            if ((Rand_ZeroOne() > 0.03f) || ((self->actor.xzDistToPlayer <= 65.0f) && (yawDiff < 0x4000))) {
                EnKaizoku_SetupSlashInline(self);
            } else if (Actor_OtherIsTargeted(play, &self->actor) && (Rand_ZeroOne() > 0.5f)) {
                EnKaizoku_SetupRollBack(self);
            } else {
                EnKaizoku_SetupCircle(self);
            }
        }

        if (!EnKaizoku_ReactToPlayer(self, play, false)) {
            if ((self->actor.xzDistToPlayer < 210.0f) && (self->actor.xzDistToPlayer > 150.0f) &&
                Actor_IsFacingPlayer(&self->actor, 0x1388)) {
                if (Actor_IsTargeted(play, &self->actor)) {
                    if (Rand_ZeroOne() > 0.5f) {
                        EnKaizoku_SetupRollForward(self);
                    } else {
                        EnKaizoku_SetupSpinAttack(self);
                    }
                } else {
                    EnKaizoku_SetupCircle(self);
                    return;
                }
            }

            if (play->gameplayFrames % 143 == 0) {
                Actor_PlaySfx(&self->actor, NA_SE_EN_PIRATE_BREATH);
            }

            if ((anim.GetCurFrame() != 0.0f) &&
                (((beforeCurFrame < 0) && (afterCurFrame >= 2)) || ((beforeCurFrame < 6) && (afterCurFrame >= 8)))) {
                Actor_PlaySfx(&self->actor, NA_SE_EN_GERUDOFT_WALK);
            }
        }
    }
}
}
