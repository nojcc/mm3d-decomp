/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Kame/z_en_kame.c.
 * `this` is `self` in C++ as in zeldaret/oot3d. MM3D plays the death animation by its index and sets a color filter of
 * its own (intensity 160 for 21 frames, where mm has 255 for 20). EnKame_SetupWalk plays the walk animation by its
 * index too, reads its last frame with FUN_00240c08, and scales the walk timer to 30 fps (x3/2, rounded).
 * EnKame_SetupPrepareToAttack waits 23 frames where mm waits 15, and stores spikesScale before angularVelocityY and
 * the speed before the timer (mm's order is the other way round in both). EnKame_SetAttackSpeed is static: MM3D
 * inlines it. */
#include "game/actors/En_Kame/z_en_kame.h"

extern "C" {

void EnKame_SetupDead(EnKame* self, PlayState* play) {
    FUN_00512ba4(&self->snapperSkelAnime, ENKAME_ANIM_DEATH);
    Actor_SetColorFilter(&self->actor, COLORFILTER_COLORFLAG_RED, 160, COLORFILTER_BUFFLAG_OPA, 21);
    self->collider.base.acFlags &= ~AC_ON;
    self->collider.base.atFlags &= ~AT_ON;
    self->collider.base.atFlags &= ~(AC_HARD | AC_HIT);
    self->actor.velocity.y = 15.0f;
    self->actor.speed = 1.5f;

    // This allows callers of this function to skip the "finishing blow" screen flash and game freeze as well
    // as the rotation that happens if the Snapper is killed by a projectile. Only EnKame_Stunned calls this
    // while passing NULL instead of play; in practice, this means that the only way to skip this code is to
    // kill the Snapper with an Ice Arrow, since that's the only attack that both stuns it and deals damage.
    if (play != NULL) {
        Enemy_StartFinishingBlow(play, &self->actor);
        if (self->actor.draw == EnKame_DrawSpikedSnapper) {
            self->actor.draw = EnKame_Draw;
        } else {
            func_800BE504(&self->actor, &self->collider);
        }
    }

    self->actor.bgCheckFlags &= ~BGCHECKFLAG_GROUND;
    self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
    self->actor.flags |= ACTOR_FLAG_UPDATE_CULLING_DISABLED;
    Actor_PlaySfx(&self->actor, NA_SE_EN_PAMET_DEAD);
    self->timer = 0;
    self->actionFunc = EnKame_Dead;
}

void EnKame_SetupWalk(EnKame* self) {
    Animation_MorphToLoop(&self->snapperSkelAnime, ENKAME_ANIM_WALK, -5.0f);
    self->actor.speed = 0.5f;
    self->timer =
        FUN_00240c08(&self->snapperSkelAnime, ENKAME_ANIM_WALK) * ((s32)Rand_ZeroFloat(5.0f) + 3) * 3.0f / 2.0f + 0.5f;
    self->targetRotY = self->actor.shape.rot.y;
    self->collider.base.acFlags |= (AC_HARD | AC_ON);
    self->collider.base.colMaterial = COL_MATERIAL_HARD;
    self->actionFunc = EnKame_Walk;
}

static void EnKame_SetAttackSpeed(EnKame* self) {
    self->actor.speed = self->angularVelocityY * (5.0f / 0x1D80);
    self->actor.shape.rot.z = self->angularVelocityY * (13.0f / 118.0f);
}

void EnKame_SetupPrepareToAttack(EnKame* self) {
    if (self->actor.draw == EnKame_Draw) {
        self->actor.draw = EnKame_DrawSpikedSnapper;
        self->spikesScale = 0.5f;
        self->angularVelocityY = 0x3B00;
        EnKame_SetAttackSpeed(self);
        self->actor.speed = 0.0f;
        self->timer = 23;
        Actor_PlaySfx(&self->actor, NA_SE_EN_PAMET_CUTTER_ON);
        self->targetPos.y = self->actor.home.pos.y - 100.0f;
    } else {
        self->actor.world.rot.y = FUN_004e81c4(&self->actor, &self->actor.home.pos);
        Math_Vec3f_Copy(&self->targetPos, &self->actor.home.pos);
        self->timer = 0;
    }

    self->actor.flags |= ACTOR_FLAG_UPDATE_CULLING_DISABLED;
    self->actionFunc = EnKame_PrepareToAttack;
}
}
