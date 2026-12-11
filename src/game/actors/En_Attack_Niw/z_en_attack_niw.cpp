/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Attack_Niw/z_en_attack_niw.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's:
 * EnAttackNiw_IsOnScreen is static (MM3D inlines it) and tests the 3DS top screen (400 by 240); its X test is
 * written as En_Pr2's, `!((screenPosX >= 0) && (screenPosX <= SCREEN_WIDTH))`, where mm has two compares.
 * EnAttackNiw_AimAtPlayer's timers are scaled for 30 frames a second (hopTimer 5, unkTimer25A 75,
 * randomAngleChangeTimer 150 and its test against 75, where mm has 3, 50, 100 and 50), and on the first landing
 * MM3D stores the wing rotations, targetRotX and targetRotY before the gravity and the two timers.
 * EnAttackNiw_AnimateWingHead (NON_MATCHING) ends after the switch (mm's Math_ApproachF calls are not in it) and its
 * timers are x1.5 (5, 3, 8; the random one Rand_ZeroFloat(30.0f) times 3.0f / 2.0f, not rounded). */
#include "game/actors/En_Attack_Niw/z_en_attack_niw.h"

extern "C" {

static s32 EnAttackNiw_IsOnScreen(EnAttackNiw* self, PlayState* play) {
    s16 screenPosX;
    s16 screenPosY;

    Actor_SetFocus(&self->actor, self->targetHeight);
    Actor_GetScreenPos(play, &self->actor, &screenPosX, &screenPosY);

    if ((self->actor.projectedPos.z < -20.0f) || !((screenPosX >= 0) && (screenPosX <= SCREEN_WIDTH)) ||
        (screenPosY < 0) || (screenPosY > SCREEN_HEIGHT)) {
        return false;
    }
    return true;
}

void EnAttackNiw_AimAtPlayer(EnAttackNiw* self, PlayState* play) {
    if (!EnAttackNiw_IsOnScreen(self, play)) {
        Actor_Kill(&self->actor);
        return;
    }

    if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
        if (self->hopTimer == 0) {
            self->hopTimer = 5;
            self->actor.velocity.y = 3.5f;
        }

        if (self->actor.gravity != -2.0f) { // first landing
            self->targetRightWingRotX = 0.0f;
            self->targetLeftWingRotX = 0.0f;
            self->targetRightWingRotZ = 0.0f;
            self->targetLeftWingRotZ = 0.0f;
            self->targetRightWingRotY = 14000.0f;
            self->targetLeftWingRotY = 14000.0f;
            self->targetRotX = 0.0f;
            self->targetRotY = self->actor.yawTowardsPlayer;
            self->actor.gravity = -2.0f;
            self->unkTimer25A = 75;
            self->randomAngleChangeTimer = 150;
        }
    }

    if (self->randomAngleChangeTimer == 75) {
        self->targetRotY = Rand_CenteredFloat(200.0f) + self->actor.yawTowardsPlayer;
    }

    Math_SmoothStepToS(&self->actor.world.rot.y, self->targetRotY, 2, self->rotStep, 0);
    Math_SmoothStepToS(&self->actor.world.rot.x, self->targetRotX, 2, self->rotStep, 0);
    Math_ApproachF(&self->rotStep, 10000.0f, 1.0f, 1000.0f);
    Math_ApproachF(&self->actor.speed, self->targetXZSpeed, 0.9f, 1.0f);

    if ((self->actor.gravity == -2.0f) && (self->unkTimer25A == 0) &&
        ((self->actor.bgCheckFlags & BGCHECKFLAG_WALL) || (self->randomAngleChangeTimer == 0))) {
        self->targetXZSpeed = 0.0f;
        self->actor.gravity = 0.0f;
        self->rotStep = 0.0f;
        self->targetRotX = self->actor.world.rot.x - 5000.0f;
        self->actionFunc = EnAttackNiw_FlyAway;

    } else if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
        EnAttackNiw_AnimateWingHead(self, play, NIW_ANIM_PECKING_SLOW_FORFLAPPING);
    } else {
        EnAttackNiw_AnimateWingHead(self, play, NIW_ANIM_PECKING_AND_WAVING);
    }
}

#ifdef NON_MATCHING
// 7 words off, compiler: struct-vfp: in NIW_ANIM_PECKING_AND_WAVING the game stores targetLeftWingRotY and
// targetLeftWingRotX with one VSTMIA after the right wing's two; armcc stores the four one by one, as in
// EnNiw_AnimateWingHead.
void EnAttackNiw_AnimateWingHead(EnAttackNiw* self, PlayState* play, s16 animIndex) {
    if (self->unkTimer24C == 0) {
        if (animIndex == 0) {
            self->targetBodyRotY = 0.0f;
        } else {
            self->targetBodyRotY = -10000.0f;
        }

        self->clearRotYToggleTimer++;
        self->unkTimer24C = 5;
        if ((self->clearRotYToggleTimer % 2) == 0) {
            self->targetBodyRotY = 0.0f;
            if (animIndex == 0) {
                self->unkTimer24C = Rand_ZeroFloat(30.0f) * 3.0f / 2.0f;
            }
        }
    }

    if (self->unkTimer250 == 0) {
        self->unkToggle28A++;
        self->unkToggle28A &= 1;

        switch (animIndex) { // only case 2 and 5 are ever called in AttackNiw
            case NIW_ANIM_STILL:
                self->targetLeftWingRotZ = 0.0f;
                self->targetRightWingRotZ = 0.0f;
                break;

            case NIW_ANIM_HEAD_PECKING:
                self->unkTimer250 = 5;
                self->targetLeftWingRotZ = 7000.0f;
                self->targetRightWingRotZ = 7000.0f;
                if (self->unkToggle28A == 0) {
                    self->targetLeftWingRotZ = 0.0f;
                    self->targetRightWingRotZ = 0.0f;
                }
                break;

            case NIW_ANIM_PECKING_AND_WAVING:
                self->unkTimer250 = 3;
                self->targetLeftWingRotZ = -10000.0f;
                self->targetRightWingRotZ = -10000.0f;
                self->targetLeftWingRotY = 25000.0f;
                self->targetRightWingRotY = 25000.0f;
                self->targetLeftWingRotX = 6000.0f;
                self->targetRightWingRotX = 6000.0f;
                if (self->unkToggle28A == 0) {
                    self->targetRightWingRotY = 8000.0f;
                    self->targetLeftWingRotY = 8000.0f;
                }
                break;

            case NIW_ANIM_PECKING_AND_FORFLAPPING:
                self->unkTimer250 = 3;
                self->targetRightWingRotY = 10000.0f;
                self->targetLeftWingRotY = 10000.0f;
                if (self->unkToggle28A == 0) {
                    self->targetRightWingRotY = 3000.0f;
                    self->targetLeftWingRotY = 3000.0f;
                }
                break;

            case NIW_ANIM_FREEZE:
                self->unusedTimer24E = 8;
                self->unkTimer24C = self->unusedTimer24E;
                break;

            case NIW_ANIM_PECKING_SLOW_FORFLAPPING:
                self->unkTimer250 = 8;
                self->targetRightWingRotY = 14000.0f;
                self->targetLeftWingRotY = 14000.0f;
                if (self->unkToggle28A == 0) {
                    self->targetRightWingRotY = 10000.0f;
                    self->targetLeftWingRotY = 10000.0f;
                }
                break;

            default:
                break;
        }
    }
}
#endif

#ifdef NON_MATCHING
// 7 words off: armcc holds the unk_020 byte in r2 and params in r1 where the game uses r1 and r0. MM3D makes the
// skeleton with FUN_00222064 (9 limbs), sets bit 3 of unk_020[0], and ends by changing to animation 2 over animation
// 5's last frame (FUN_0046bf8c, FUN_00240c08).
void EnAttackNiw_Init(Actor* thisx, PlayState* play) {
    EnAttackNiw* self = (EnAttackNiw*)thisx;

    Actor_ProcessInitChain(&self->actor, sEnAttackNiwInitChain);
    ActorShape_Init(&self->actor.shape, 0.0f, ActorShadow_DrawCircle, 25.0f);
    FUN_00222064(&self->actor, play, &self->skelAnime, 0, 0, (s32)self->jointTable, (s32)self->morphTable, 9);
    self->actor.unk_020[0] |= 8;

    if (self->actor.params < 0) {
        self->actor.params = ATTACK_NIW_REGULAR;
    }

    Actor_SetScale(&self->actor, 0.01f);
    self->actor.gravity = 0.0f;

    self->randomTargetCenterOffset.x = Rand_CenteredFloat(100.0f);
    self->randomTargetCenterOffset.y = Rand_CenteredFloat(10.0f);
    self->randomTargetCenterOffset.z = Rand_CenteredFloat(100.0f);

    Actor_SetScale(&self->actor, 0.01f);
    self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
    self->actor.shape.rot.y = self->actor.world.rot.y = (Rand_ZeroOne() - 0.5f) * 60000.0f;
    self->actionFunc = EnAttackNiw_EnterViewFromOffscreen;
    FUN_0046bf8c(&self->skelAnime, (struct AnimationHeader*)NIW_ANIM_PECKING_AND_WAVING, 1.0f, 0.0f,
                 FUN_00240c08(&self->skelAnime, (struct AnimationHeader*)NIW_ANIM_PECKING_SLOW_FORFLAPPING),
                 ANIMMODE_LOOP, -10.0f);
}
#endif
}
