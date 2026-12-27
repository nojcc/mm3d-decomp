/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Dinofos/z_en_dinofos.c.
 * EnDinofos_Dodge, in its own unit so the matched functions in the other units stay as they are. `this` is `self`.
 * EnDinofos_IsFacingPlayer, EnDinofos_SetupDodgeProjectile and EnDinofos_SetupChooseJump are static: MM3D inlines them.
 * MM3D's: the two yaw tests and EnDinofos_IsFacingPlayer subtract the sum of the head and body yaw (0x40FAD8, 0x40FBAC,
 * 0x40FC84), where mm subtracts each in turn; EnDinofos_SetupDodgeProjectile clears circlingRate before it sets the
 * timer (0x40FB3C, 0x40FB44), which is 15 (0x40FAC0; mm 10: 20 to 30 frames a second); the animations are indices, so
 * Animation_Change is FUN_0046bf8c (0x40FB28) and Animation_MorphToPlayOnce FUN_00515538 (0x40FBD4). */
#include "game/actors/En_Dinofos/z_en_dinofos.h"

extern "C" {

static s32 EnDinofos_IsFacingPlayer(EnDinofos* self) {
    s16 angleToPlayer = self->actor.yawTowardsPlayer - (self->headRotY + self->actor.shape.rot.y);

    if (ABS_ALT(angleToPlayer) < 0x3000) {
        return true;
    }
    return false;
}

static void EnDinofos_SetupDodgeProjectile(EnDinofos* self, s16 angleToProjectile) {
    if (angleToProjectile >= 0) {
        self->actor.speed = -15.0f;
    } else {
        self->actor.speed = 15.0f;
    }
    FUN_0046bf8c(&self->skelAnime, EN_DINOFOS_ANIM_SIDESTEP, self->actor.speed * (1.0f / 7.5f), 0.0f, 0.0f,
                 ANIMMODE_LOOP, -4.0f);
    self->actor.world.rot.y = BINANG_ADD(self->actor.shape.rot.y, 0x4000);
    self->circlingRate = 0.0f;
    self->sidestepTimer = 15;
    EnDinofos_EnableBumperCollision(self);
    self->actionFunc = EnDinofos_DodgeProjectile;
}

static void EnDinofos_SetupChooseJump(EnDinofos* self, s32 jumpType) {
    if (jumpType == DINOFOS_JUMP_TYPE_FORWARD) {
        FUN_00515538(&self->skelAnime, EN_DINOFOS_ANIM_JUMP, 2.0f);
        EnDinofos_EnableBumperCollision(self);
    } else {
        FUN_00515538(&self->skelAnime, EN_DINOFOS_ANIM_JUMP, -1.0f);
        if ((jumpType == DINOFOS_JUMP_TYPE_BACKWARD) || (jumpType == DINOFOS_JUMP_TYPE_SLASH)) {
            self->bodyAndFireCollider.base.acFlags &= ~AC_ON;
            EnDinofos_EnableBumperCollision(self);
        }
    }

    self->actor.speed = 0.0f;
    self->jumpType = jumpType;
    self->actor.world.rot.y = self->actor.shape.rot.y;
    self->actionFunc = EnDinofos_ChooseJump;
}

s32 EnDinofos_Dodge(EnDinofos* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    s16 angleToProjectile;
    s16 angleToBombchu;
    Actor* actor;
    s32 i;

    actor = func_800BC270(play, &self->actor, 80.0f, 0x138B0);
    if (actor != NULL) {
        angleToProjectile = Actor_WorldYawTowardActor(&self->actor, actor) - (self->actor.shape.rot.y + self->headRotY);
        if (ABS_ALT(angleToProjectile) < 0x3000) {
            EnDinofos_SetupDodgeProjectile(self, angleToProjectile + self->headRotY);
            Actor_PlaySfx(&self->actor, NA_SE_EN_RIZA_WARAU);
            return true;
        }
    }

    actor = func_800BC444(play, &self->actor, 80.0f);
    if ((actor != NULL) && (actor->id == ACTOR_EN_BOM_CHU)) {
        angleToBombchu = Actor_WorldYawTowardActor(&self->actor, actor) - (self->actor.shape.rot.y + self->headRotY);
        if (ABS_ALT(angleToBombchu) < 0x3000) {
            EnDinofos_SetupChooseJump(self, DINOFOS_JUMP_TYPE_IN_PLACE);
            Actor_PlaySfx(&self->actor, NA_SE_EN_RIZA_WARAU);
            return true;
        }
    }

    if (play->actorCtx.unk2 != 0) {
        EnDinofos_SetupChooseJump(self, DINOFOS_JUMP_TYPE_IN_PLACE);
        return true;
    }

    if ((self->actor.xzDistToPlayer < 100.0f) && (player->meleeWeaponState != 0) && self->actor.isLockedOn &&
        (Rand_ZeroOne() < 0.5f) && EnDinofos_IsFacingPlayer(self) && Player_IsFacingActor(&self->actor, 0x2000, play)) {
        if (Rand_ZeroOne() < 0.5f) {
            EnDinofos_SetupChooseJump(self, DINOFOS_JUMP_TYPE_BACKWARD);
        } else {
            EnDinofos_SetupChooseJump(self, DINOFOS_JUMP_TYPE_SLASH);
        }
        Actor_PlaySfx(&self->actor, NA_SE_EN_RIZA_WARAU);
        return true;
    }

    if ((GET_PLAYER_FORM == PLAYER_FORM_GORON) && (player->actor.velocity.y < -5.0f) && (player->av1.actionVar1 == 1) &&
        (!self->isDodgingGoronPound)) {
        self->isDodgingGoronPound = true;
        for (i = 0; i < DINOFOS_COLLIDER_FIRE_START_INDEX; i++) {
            self->bodyAndFireCollider.elements[i].base.acDmgInfo.dmgFlags &= ~0x400;
        }
    }

    return false;
}
}
