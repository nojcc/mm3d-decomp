/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Kaizoku/z_en_kaizoku.c.
 * `this` is `self` in C++ as in zeldaret/oot3d. EnKaizoku_Stunned's 90 is mm's 60 scaled for 30 frames a second, and it
 * sets the hookshot flag before it clears the damage effect. */
#include "game/actors/En_Kaizoku/z_en_kaizoku.h"

extern "C" {

void EnKaizoku_Stunned(EnKaizoku* self, PlayState* play) {
    if (self->drawDmgEffType == ACTOR_DRAW_DMGEFF_FROZEN_SFX) {
        if ((self->drawDmgEffTimer != 0) && (self->drawDmgEffTimer < 90)) {
            self->drawDmgEffType = ACTOR_DRAW_DMGEFF_FROZEN_NO_SFX;
        }
    }

    if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND_TOUCH) {
        self->actor.speed = 0.0f;
    }

    if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
        if (self->actor.speed < 0.0f) {
            self->actor.speed += 0.05f;
        }
    }

    if ((self->iceTimer == 0) && (self->drawDmgEffTimer == 0) &&
        !CHECK_FLAG_ALL(self->actor.flags, ACTOR_FLAG_HOOKSHOT_ATTACHED) &&
        (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND)) {
        self->animationsDisabled = false;
        EnKaizoku_ReactToPlayer(self, play, true);

        if ((self->drawDmgEffType == ACTOR_DRAW_DMGEFF_FROZEN_SFX) ||
            (self->drawDmgEffType == ACTOR_DRAW_DMGEFF_FROZEN_NO_SFX)) {
            Actor_SpawnIceEffects(play, &self->actor, self->bodyPartsPos, KAIZOKU_BODYPART_MAX, 2, 0.7f, 0.4f);
            self->actor.flags |= ACTOR_FLAG_HOOKSHOT_PULLS_PLAYER;
            self->drawDmgEffTimer = 0;
            self->drawDmgEffType = ACTOR_DRAW_DMGEFF_FIRE;
        }
    }
}

#ifdef NON_MATCHING
// 67 words off, most of them literal-pool offsets one word out: the game addresses curFrame and playSpeed from the
// skeleton plus 0x3C, which this does not, and allocates the yaw differences' registers the other way.
void EnKaizoku_SpinAttack(EnKaizoku* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    f32 curFrame = FUN_004ab850(&self->skelAnime);
    s16 yawDiff;
    s16 angleToPlayer;
    s32 pad;

    if (self->spinAttackState < 2) {
        if (self->swordCollider.base.atFlags & AT_BOUNCED) {
            self->swordCollider.base.atFlags &= ~(AT_BOUNCED | AT_HIT);
            self->spinAttackState = 1;
            self->skelAnime.playSpeed = 1.0f;
        }
    }

    if (self->skelAnime.curFrame <= 8.0f) {
        self->actor.shape.rot.y = self->actor.world.rot.y = self->actor.yawTowardsPlayer;
    } else if (FUN_004cfac0(&self->skelAnime, 18.6f, 2.0f / 3)) {
        Actor_SpawnFloorDustRing(play, &self->actor, &self->leftFootPos, 3.0f, 2, 2.0f, 0, 0, false);
        Actor_SpawnFloorDustRing(play, &self->actor, &self->rightFootPos, 3.0f, 2, 2.0f, 0, 0, false);
        self->actor.speed = 10.0f;
        self->swordState = 1;
        Actor_PlaySfx(&self->actor, NA_SE_EN_PIRATE_ATTACK);
    } else if (FUN_004cfac0(&self->skelAnime, 27.0f, 2.0f / 3)) {
        self->actor.speed = 0.0f;
    } else if (FUN_004cfac0(&self->skelAnime, 30.0f, 2.0f / 3)) {
        self->swordState = -1;
    }

    self->animationsDisabled = false;
    if ((curFrame >= self->animEndFrame) && (self->spinAttackState < 2)) {
        if (!Actor_IsFacingPlayer(&self->actor, 0x1554)) {
            EnKaizoku_SetupReady(self);
            self->combatTimer = (Rand_ZeroOne() * 5.0f + 5.0f) * 3.0f * 0.5f + 0.5f;
            self->lookTimer = 69;
            return;
        }

        if (self->spinAttackState != 0) {
            EnKaizoku_SetupRollBack(self);
            return;
        }

        if ((Rand_ZeroOne() > 0.7f) || (self->actor.xzDistToPlayer >= 120.0f)) {
            EnKaizoku_SetupReady(self);
            self->combatTimer = (Rand_ZeroOne() * 5.0f + 5.0f) * 3.0f * 0.5f + 0.5f;
            return;
        }

        self->actor.world.rot.y = self->actor.yawTowardsPlayer;
        if (BREG(12) * 0.1f + 0.01f * 40.0f < Rand_ZeroOne()) {
            EnKaizoku_SetupBlock(self);
            return;
        }

        angleToPlayer = ABS_ALT(player->actor.shape.rot.y - self->actor.shape.rot.y);
        if (angleToPlayer <= 0x2710) {
            yawDiff = ABS_ALT(self->actor.yawTowardsPlayer - self->actor.shape.rot.y);
            if (yawDiff > 0x4000) {
                self->actor.world.rot.y = self->actor.yawTowardsPlayer;
                EnKaizoku_SetupCircle(self);
            } else {
                EnKaizoku_ReactToPlayer(self, play, true);
            }
        } else {
            EnKaizoku_SetupCircle(self);
        }
    }
}
#endif
}
