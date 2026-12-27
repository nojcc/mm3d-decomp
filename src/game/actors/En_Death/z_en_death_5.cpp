/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Death/z_en_death.c: EnDeath_ApproachPlayer. `this` is `self`. EnDeath_Float,
 * EnDeath_ProjectileApproaching and the four EnDeath_Setup* functions are static: MM3D inlines them. FUN_0025197c
 * (0x53BCDC), FUN_003bace0 (0x53BD48), FUN_00335904 (0x53BE10) and FUN_003bc470 stand where mm has
 * EnDeath_BlockProjectile, EnDeath_SwingAttack, EnDeath_StartBatSwarm and EnDeath_SpinAttack; FUN_004e81bc where it has
 * Actor_WorldPitchTowardPoint (0x53BC74) and FUN_00515538 where it has Animation_MorphToPlayOnce (0x53BD88). The
 * animations are indices. The sounds are numbers: each is one more than mm's id at the enemy bank's offset.
 * MM3D's:
 * - no test of lightSettingOverride at the start (mm: 20 becomes 26); FUN_004cfab0 updates the skeleton (0x53BB6C)
 * - the float timer starts at 60 and turns 0x444 a frame, mm's 40 and 0x666 (0x53BB2C, 0x53BB38)
 * - SkelAnime_GetEndFrame reads the end frame: armlink puts its load in place of the call (0x53BB94,
 *   symbols/removed.csv)
 * - when animation 10 reaches its end frame, animation 6 starts (0x53BB8C to 0x53BBD0)
 * - params is compared with 3, mm's 5 (0x53BBF8, 0x53BD60); the attack timer with 150, mm's 100 (0x53BCF0)
 * - each animation change also sets unk_89 (0x53BBC4, 0x53BCB0, 0x53BD24, 0x53BD78, 0x53BE9C)
 * - FUN_0046bf8c starts the spin at speed 1.5 where mm calls Animation_MorphToLoop (0x53BCB4, 0x53BEAC)
 * - blocking sets the timers to 46 and 45, mm's 31 and 30 (0x53BCB8); the spin straight out of it, to 15 and 14, mm's
 *   10 and 9 (0x53BECC)
 * - the swing stores the speed before the two timers, mm after them (0x53BD34 to 0x53BD40)
 * - the bat swarm has 15 minideaths, mm's 20 (0x53BD94 to 0x53BE0C). */
#include "game/actors/En_Death/z_en_death.h"
#include "game/actors/En_Minideath/z_en_minideath.h"

extern "C" {

static void EnDeath_Float(EnDeath* self) {
    Actor_PlaySfx_Flagged(&self->actor, 0x10006C9);

    if (self->floatTimer == 0) {
        self->floatTimer = 60;
    }
    self->floatTimer--;
    self->actor.world.pos.y = self->actor.home.pos.y + (1.0f - Math_CosS(self->floatTimer * 0x444)) * 7.5f;
}

static s32 EnDeath_ProjectileApproaching(EnDeath* self, PlayState* play) {
    Actor* projectileActor =
        func_800BC270(play, &self->actor, 80.0f, 0x10000 | 0x2000 | 0x1000 | 0x800 | 0x80 | 0x20 | 0x10);
    s16 angle;

    if (projectileActor != NULL) {
        angle = Actor_WorldYawTowardActor(&self->actor, projectileActor) - self->actor.shape.rot.y;

        if (ABS_ALT(angle) < 0x2000) {
            angle = FUN_004e81bc(projectileActor, &self->actor.focus.pos) - projectileActor->world.rot.x;

            if (ABS_ALT(angle) < 0x3000) {
                return true;
            }
        }
    }
    return false;
}

static void EnDeath_SetupBlockProjectile(EnDeath* self) {
    SkelAnime_SetUnk89(&self->skelAnime, true);
    FUN_0046bf8c(&self->skelAnime, (struct AnimationHeader*)8, 1.5f, 0.0f, 0.0f, ANIMMODE_LOOP, -3.0f);
    self->weaponColliderLastUpdateTime = 46;
    self->actionTimer = 45;
    self->actor.speed = 0.0f;
    EnDeath_UpdateSpinAttackTris(self);
    self->unk_8CB0 = true;
    self->numScytheAfterImages = -3;
    self->actionFunc = FUN_0025197c;
}

static void EnDeath_SetupSwingAttack(EnDeath* self) {
    SkelAnime_SetUnk89(&self->skelAnime, false);
    FUN_0046bf8c(&self->skelAnime, (struct AnimationHeader*)0, 1.0f, 0.0f, 10.0f, ANIMMODE_ONCE, -3.0f);
    self->actor.speed = 8.0f;
    self->actionTimer = 0;
    self->floatTimer = 0;
    Actor_PlaySfx(&self->actor, 0x100071C);
    self->actionFunc = FUN_003bace0;
}

static void EnDeath_SetupStartBatSwarm(EnDeath* self) {
    s32 i;

    Actor_PlaySfx(&self->actor, 0x1000719);
    SkelAnime_SetUnk89(&self->skelAnime, false);
    FUN_00515538(&self->skelAnime, (struct AnimationHeader*)1, 5.0f);
    self->actor.speed = 0.0f;

    for (i = 0; i < ARRAY_COUNT(self->miniDeaths); i++) {
        self->miniDeaths[i]->actor.params = MINIDEATH_ACTION_START_SWARM;
    }

    self->floatTimer = 0;
    self->actionFunc = FUN_00335904;
}

static void EnDeath_SetupSpinAttack(EnDeath* self) {
    if (self->actionFunc != FUN_0025197c) {
        SkelAnime_SetUnk89(&self->skelAnime, true);
        FUN_0046bf8c(&self->skelAnime, (struct AnimationHeader*)8, 1.5f, 0.0f, 0.0f, ANIMMODE_LOOP, -3.0f);
        self->numScytheAfterImages = -3;
        self->actionTimer = 0;
        self->weaponColliderLastUpdateTime = -1;
        self->unk_8CB0 = true;
        self->actor.speed = 0.0f;
    } else {
        self->actionTimer = 15;
        self->weaponColliderLastUpdateTime = 14;
        self->actor.speed = 10.0f;
    }
    EnDeath_UpdateSpinAttackTris(self);
    self->actionFunc = FUN_003bc470;
}

void EnDeath_ApproachPlayer(EnDeath* self, PlayState* play) {
    EnDeath_Float(self);
    FUN_004cfab0(&self->skelAnime);
    Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 8, 0x1000, 0x100);
    if (FUN_0022dc60(&self->skelAnime, SkelAnime_GetEndFrame(&self->skelAnime), 2.0f / 3.0f) &&
        self->skelAnime.unk_3C.animation == (struct AnimationHeader*)10) {
        SkelAnime_SetUnk89(&self->skelAnime, false);
        Animation_MorphToLoop(&self->skelAnime, (struct AnimationHeader*)6, 10.0f);
    }

    if (self->actionTimer > 0) {
        self->actionTimer--;
    }
    if (self->actor.params < 3 && Rand_ZeroOne() < 0.4f && EnDeath_ProjectileApproaching(self, play)) {
        EnDeath_SetupBlockProjectile(self);
    } else if (self->actionTimer < 150 && self->actor.xzDistToPlayer < 200.0f) {
        EnDeath_SetupSwingAttack(self);
    } else if (self->actionTimer == 0) {
        if (self->actor.params >= 3) {
            EnDeath_SetupStartBatSwarm(self);
        } else {
            EnDeath_SetupSpinAttack(self);
        }
    }
}
}
