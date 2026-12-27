/* armcc 5.04 b82. EnWiz_MoveMagicProjectile is NON_MATCHING: see the comment on it. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Wiz_Fire/z_en_wiz_fire.c.
 * EnWiz_MoveMagicProjectile, in its own unit so the matched functions in the other units stay as they are. `this`
 * is `self`.
 * MM3D's:
 * - The projectile turns 3333 a frame (mm 5000). The timers are 3/2 of mm's: 15, 150 and 150 for 10, 100 and 100.
 *   The melting sound's radius is 75 (mm 50).
 * - It also lands on water (depthInWater >= 0).
 * - The velocity is turned by a copy of the actor's matrix, where mm pushes and pops the matrix stack.
 * - The scale is cleared before the timer as the arcing projectile ends, and Actor_Spawn takes a last argument.
 * - sPoolHitByIceArrow is a field of PlayState. */
#include "game/actors/En_Wiz_Fire/z_en_wiz_fire.h"
#include "game/actors/En_Wiz/z_en_wiz.h"

extern "C" {

#ifdef NON_MATCHING
// 2 words off. It matches with the velocity turned by a method of the matrix that nothing shows the game has,
// which is steering (CONTRIBUTING section 6).
void EnWiz_MoveMagicProjectile(EnWizFire* self, PlayState* play) {
    Vec3fCtor velocity(0.0f, 0.0f, 0.0f);

    self->actor.world.rot.z += 3333;

    if (self->type != EN_WIZ_FIRE_TYPE_MAGIC_PROJECTILE) {
        self->targetScale = 0.01f;
    } else {
        self->targetScale = 0.02f;
    }

    if ((self->timer == 0) && (self->scale < 0.001f)) {
        Math_Vec3f_Copy(&self->actor.velocity, &gZeroVec3f);
        self->action = EN_WIZ_FIRE_ACTION_KILL_MAGIC_PROJECTILE;
        self->increaseLowestUsedIndexTimer = 0;
        self->actionFunc = EnWiz_KillMagicProjectile;
        return;
    }

    if (self->timer == 0) {
        self->targetScale = 0.0f;
    }

    Math_ApproachF(&self->scale, self->targetScale, 0.2f, 0.01f);

    if (self->wallCheckTimer == 0) {
        if ((self->actor.bgCheckFlags & BGCHECKFLAG_WALL) && (self->type == EN_WIZ_FIRE_TYPE_MAGIC_PROJECTILE) &&
            (self->timer != 0) && (self->actor.bgCheckFlags & BGCHECKFLAG_WALL)) {
            play->sPoolHitByIceArrow = false;
            self->timer = 0;
            self->targetScale = 0.0f;
        }
    }

    if (((self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) || (self->actor.depthInWater >= 0.0f)) &&
        (self->poolTimer == 0)) {

        if (self->type == EN_WIZ_FIRE_TYPE_ARCING_MAGIC_PROJECTILE) {
            self->increaseLowestUsedIndexTimer = 15;

            Mtx34 mtx(self->actor.modelMtx);
            FUN_00226120(&mtx, MTXMODE_NEW,
                         BINANG_TO_RAD((s16)(TRUNCF_BINANG(Rand_CenteredFloat(0x100)) + self->actor.world.rot.y)));
            velocity.z = Rand_CenteredFloat(2.0f) + 8.0f;
            FUN_00224540(&self->actor.velocity, &mtx, &velocity);

            self->actor.velocity.y = 6.0f;
            self->actor.gravity = -0.7f;

            if (!self->hasSpawnedSmallFlame) {
                Actor_Spawn(&play->actorCtx, play, ACTOR_EN_WIZ_FIRE, self->actor.world.pos.x,
                            self->actor.world.pos.y - 10.0f, self->actor.world.pos.z, 0, 0, 0,
                            EN_WIZ_FIRE_TYPE_SMALL_FLAME, true);
                self->hasSpawnedSmallFlame = true;
            }

            self->scale = 0.0f;
            self->timer = 0;
            Math_Vec3f_Copy(&self->actor.velocity, &gZeroVec3f);
            self->action = EN_WIZ_FIRE_ACTION_KILL_MAGIC_PROJECTILE;
            self->increaseLowestUsedIndexTimer = 0;
            self->actionFunc = EnWiz_KillMagicProjectile;
            return;
        }

        if ((self->type == EN_WIZ_FIRE_TYPE_MAGIC_PROJECTILE) && (self->timer != 0)) {
            if (self->actor.floorBgId == BGCHECK_SCENE) {
                self->poolTimer = 150;
                if (!self->isIceType) {
                    s16 arcingProjectileRotY = 0;
                    s32 i;

                    for (i = 0; i < 5; i++) {
                        Actor_Spawn(&play->actorCtx, play, ACTOR_EN_WIZ_FIRE, self->actor.world.pos.x,
                                    self->actor.world.pos.y, self->actor.world.pos.z, 0, arcingProjectileRotY, 0,
                                    EN_WIZ_FIRE_TYPE_ARCING_MAGIC_PROJECTILE, true);
                        arcingProjectileRotY += BINANG_ADD((s32)Rand_CenteredFloat(0x1000), 0x10000 / 5);
                    }

                    Actor_PlaySfx(&self->actor, NA_SE_IT_BOMB_EXPLOSION);
                    self->poolTimer = FUN_001f7488(70, 30);
                    if (self->poolTimer != 0) {
                        Actor_PlaySfx(&self->actor, NA_SE_EN_WIZ_EXP);
                    }
                } else if (self->poolTimer != 0) {
                    Actor_PlaySfx(&self->actor, NA_SE_EV_ICE_FREEZE);
                }

                Math_Vec3f_Copy(&self->actor.velocity, &gZeroVec3f);
                self->timer = 0;
                self->action = EN_WIZ_FIRE_ACTION_POOL;
                self->scale = 0.0f;
                self->actionFunc = EnWiz_Pool;
            }

            return;
        }
    }

    if ((self->type != EN_WIZ_FIRE_TYPE_REFLECTED_MAGIC_PROJECTILE) && (self->timer != 0)) {
        if (self->collider.base.acFlags & AC_HIT) {
            self->collider.base.acFlags &= ~AC_HIT;
            if (self->collider.elem.acHitElem->atDmgInfo.dmgFlags == 0x1000) {
                self->timer = 0;
                self->hitByIceArrow = true;
                SoundSource_PlaySfxAtFixedWorldPos(play, &self->actor.world.pos, 75, NA_SE_EV_ICE_MELT);
            }
        }

        if (Player_HasMirrorShieldEquipped(play) && (self->collider.base.atFlags & AT_BOUNCED)) {
            Actor_PlaySfx(&self->actor, NA_SE_IT_SHIELD_REFLECT_MG);
            self->collider.base.atFlags &= ~(AT_TYPE_ENEMY | AT_BOUNCED | AT_HIT);
            self->collider.base.atFlags |= AT_TYPE_PLAYER;
            self->collider.elem.atDmgInfo.dmgFlags = 0x20;
            self->collider.elem.atDmgInfo.damage = 2;
            self->timer = 150;
            self->type = EN_WIZ_FIRE_TYPE_REFLECTED_MAGIC_PROJECTILE;
            self->actor.velocity.x *= -1.0f;
            self->actor.velocity.y *= -0.5f;
            self->actor.velocity.z *= -1.0f;

            if ((self->actor.parent != NULL) && (self->actor.parent->id == ACTOR_EN_WIZ) &&
                (self->actor.parent->update != NULL)) {
                ((EnWiz*)self->actor.parent)->hasActiveProjectile = false;
            }
        }
    }
}
#endif
}
