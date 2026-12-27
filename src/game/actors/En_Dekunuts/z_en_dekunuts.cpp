/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Dekunuts/z_en_dekunuts.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's animation calls:
 * SkelAnime_Update is FUN_004cfab0, Animation_OnFrame(skel, 0.0f) is FUN_004cfac0(skel, 0.0f, 2/3), and the burrow
 * animation is an index (FUN_00515538). func_808BDC9C and func_808BE1CC are static: MM3D inlines them. In
 * func_808BDFB8 the burrow branch stores speed before mass and flags (mm's: last); func_808BE1CC plays the panting
 * animation by index (FUN_00512ba4), stores speed before unk_190, and sets unk_190 to 5 (mm's 3). func_808BE3FC
 * inlines func_808BD3B4, func_808BDCF0, func_808BE294 and func_808BDF60 (static here): func_808BDCF0 sets unk_190 to
 * 120 (mm's 80) and func_808BDF60 to 3 (mm's 2), both play their animations by index, and func_808BE294's color filter
 * is 160 strong (mm's 255) for 21 frames (the damage animation's last frame). func_808BD8D8 inlines func_808BDA08
 * (static here), which plays the spit animation by index (FUN_0050f550).
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "game/actors/En_Dekunuts/z_en_dekunuts.h"

extern "C" {

static void func_808BDC9C(EnDekunuts* self) {
    FUN_00515538(&self->skelAnime, DEKU_SCRUB_ANIM_BURROW, -5.0f);
    self->unk_190 = 0;
    Actor_PlaySfx(&self->actor, NA_SE_EN_NUTS_DOWN);
    self->actionFunc = func_808BDD54;
}

void func_808BD7D4(EnDekunuts* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
    if (FUN_004cfac0(&self->skelAnime, 0.0f, 2.0f / 3)) {
        if (self->unk_190 != 0) {
            self->unk_190--;
        }
    }

    if ((self->unk_190 == 0) || ((self->actor.xzDistToPlayer < 120.0f) && Player_GetMask(play) != PLAYER_MASK_STONE)) {
        func_808BDC9C(self);
    }
}

static void func_808BDA08(EnDekunuts* self) {
    FUN_0050f550(&self->skelAnime, DEKU_SCRUB_ANIM_SPIT);
    self->unk_190 = self->unk_194;
    self->actionFunc = func_808BDA4C;
}

void func_808BD8D8(EnDekunuts* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
    if (FUN_004cfac0(&self->skelAnime, 0.0f, 2.0f / 3)) {
        if (self->unk_190 != 0) {
            self->unk_190--;
        }
    }

    if (!(self->unk_190 & 0x1000)) {
        Math_ApproachS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 2, 0xE38);
    }

    if (self->unk_190 == 0x1000) {
        if ((self->actor.xzDistToPlayer > 480.0f) ||
            ((self->actor.params == ENDEKUNUTS_GET_FF00_0) && (self->actor.xzDistToPlayer < 120.0f)) ||
            (Player_GetMask(play) == PLAYER_MASK_STONE)) {
            func_808BDC9C(self);
        } else {
            func_808BDA08(self);
        }
    } else if (self->unk_190 == 0) {
        if (Player_GetMask(play) == PLAYER_MASK_STONE) {
            func_808BDC9C(self);
        } else {
            func_808BDA08(self);
        }
    }
}

static void func_808BE1CC(EnDekunuts* self) {
    FUN_00512ba4(&self->skelAnime, DEKU_SCRUB_ANIM_PANTING);
    self->actor.speed = 0.0f;
    self->unk_190 = 5;
    if (self->unk_18D != 0) {
        self->unk_18D--;
    }
    self->actionFunc = func_808BE22C;
}

void func_808BDFB8(EnDekunuts* self, PlayState* play) {
    s16 yaw;
    s16 yaw2;

    FUN_004cfab0(&self->skelAnime);
    if (FUN_004cfac0(&self->skelAnime, 0.0f, 2.0f / 3)) {
        if (self->unk_190 != 0) {
            self->unk_190--;
        }
    }

    if (self->unk_18C != 0) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_NUTS_WALK);
        self->unk_18C = 0;
    } else {
        self->unk_18C = 1;
    }

    Math_StepToF(&self->actor.speed, 7.5f, 1.0f);
    if (!Math_SmoothStepToS(&self->actor.world.rot.y, self->unk_192, 1, 0xE38, 0xB6)) {
        if (self->actor.bgCheckFlags & BGCHECKFLAG_WATER) {
            self->unk_192 = FUN_004e81c4(&self->actor, &self->actor.home.pos);
        } else if (self->actor.bgCheckFlags & BGCHECKFLAG_WALL) {
            self->unk_192 = self->actor.wallYaw;
        } else if (self->unk_18D == 0) {
            yaw = FUN_004e81c4(&self->actor, &self->actor.home.pos);
            yaw2 = yaw - self->actor.yawTowardsPlayer;
            if (ABS_ALT(yaw2) > 0x2000) {
                self->unk_192 = yaw;
            } else {
                self->unk_192 = (((yaw2 >= 0) ? 1 : -1) * -0x2000) + self->actor.yawTowardsPlayer;
            }
        } else {
            self->unk_192 = BINANG_ROT180(self->actor.yawTowardsPlayer);
        }
    }

    self->actor.shape.rot.y = BINANG_ROT180(self->actor.world.rot.y);
    if ((self->unk_18D == 0) && (FUN_00503b04(&self->actor, &self->actor.home.pos) < 20.0f) &&
        (fabsf(self->actor.world.pos.y - self->actor.home.pos.y) < 2.0f)) {
        self->actor.speed = 0.0f;
        self->actor.colChkInfo.mass = MASS_IMMOVABLE;
        self->actor.flags &= ~ACTOR_FLAG_DRAW_CULLING_DISABLED;
        func_808BDC9C(self);
    } else if (self->unk_190 == 0) {
        func_808BE1CC(self);
    }
}

static void func_808BD3B4(EnDekunuts* self, PlayState* play) {
    if (self->drawDmgEffType == ACTOR_DRAW_DMGEFF_FROZEN_NO_SFX) {
        self->drawDmgEffType = ACTOR_DRAW_DMGEFF_FIRE;
        self->collider.base.colMaterial = COL_MATERIAL_HIT6;
        self->drawDmgEffAlpha = 0.0f;
        Actor_SpawnIceEffects(play, &self->actor, self->bodyPartsPos, ENDEKUNUTS_BODYPART_MAX, 2, 0.2f, 0.2f);
    }
}

static void func_808BDCF0(EnDekunuts* self) {
    FUN_00515538(&self->skelAnime, DEKU_SCRUB_ANIM_BURROW, -5.0f);
    self->collider.base.acFlags &= ~AC_ON;
    self->unk_190 = 120;
    Actor_PlaySfx(&self->actor, NA_SE_EN_NUTS_DOWN);
    self->actionFunc = func_808BDD54;
}

static void func_808BDF60Inline(EnDekunuts* self) {
    FUN_00512ba4(&self->skelAnime, DEKU_SCRUB_ANIM_RUN);
    self->unk_190 = 3;
    self->unk_18C = 0;
    self->collider.base.acFlags |= AC_ON;
    self->actionFunc = func_808BDFB8;
}

static void func_808BE294(EnDekunuts* self, s32 arg1) {
    FUN_00515538(&self->skelAnime, DEKU_SCRUB_ANIM_DAMAGE, -3.0f);
    if (self->actor.params == ENDEKUNUTS_GET_FF00_0) {
        self->actor.speed = 10.0f;
        if (arg1) {
            func_800BE504(&self->actor, &self->collider);
        }
    }

    self->actor.world.rot.x = 0;
    self->collider.base.acFlags &= ~AC_ON;
    self->actionFunc = func_808BE358;
    Actor_PlaySfx(&self->actor, NA_SE_EN_NUTS_DAMAGE);
    Actor_PlaySfx(&self->actor, NA_SE_EN_CUTBODY);
    Actor_SetColorFilter(&self->actor, COLORFILTER_COLORFLAG_RED, 160, COLORFILTER_BUFFLAG_OPA,
                         DEKU_SCRUB_ANIM_DAMAGE_LAST_FRAME);
}

void func_808BE3FC(EnDekunuts* self, PlayState* play) {
    if (self->unk_190 != 0) {
        self->unk_190--;
    }

    if (self->unk_190 == 0) {
        func_808BD3B4(self, play);
        if (self->actor.params == ENDEKUNUTS_GET_FF00_1) {
            func_808BDCF0(self);
        } else if (self->actor.colChkInfo.health == 0) {
            func_808BE294(self, false);
        } else {
            self->actor.world.rot.y = self->actor.shape.rot.y;
            func_808BDF60Inline(self);
        }
    }
}

#ifdef NON_MATCHING
// 18 words off: the game reaches mm's two function-local colors as one address (env, prim at env - 4) in the unit's
// .data, which this file doesn't place yet (they are externs here), and orders the y + 18 load around that. MM3D
// spawns the flower with its own id and Actor_Spawn's last argument (1), and passes model indices to the bursts.
void func_808BE4D4(EnDekunuts* self, PlayState* play) {
    s32 pad;
    Vec3f sp40;

    if (FUN_004cfab0(&self->skelAnime)) {
        CopyF32(&sp40.x, &self->actor.world.pos.x);
        sp40.y = self->actor.world.pos.y + 18.0f;
        CopyF32(&sp40.z, &self->actor.world.pos.z);
        EffectSsDeadDb_Spawn(play, &sp40, &gZeroVec3f, &gZeroVec3f, &D_808BEF90, &D_808BEF94, 200, 0, 13);
        SoundSource_PlaySfxAtFixedWorldPos(play, &self->actor.world.pos, 11, NA_SE_EN_EXTINCT);
        sp40.y = self->actor.world.pos.y + 10.0f;
        EffectSsHahen_SpawnBurst(play, &sp40, 3.0f, 0, 12, 3, 15, HAHEN_OBJECT_DEFAULT, 10, -1);
        Item_DropCollectibleRandom(play, &self->actor, &self->actor.world.pos, 0xE0);
        Actor_Spawn(&play->actorCtx, play, ACTOR_OBJ_ETCETERA_MM3D, self->actor.home.pos.x, self->actor.home.pos.y,
                    self->actor.home.pos.z, 0, self->actor.home.rot.y, 0,
                    DEKU_FLOWER_PARAMS(DEKU_FLOWER_TYPE_PINK_WITH_INITIAL_BOUNCE), 1);
        EffectSsHahen_SpawnBurst(play, &self->actor.home.pos, 6.0f, 0, 6, 2, 15, OBJECT_DEKUNUTS_MM3D, 10,
                                 DEKU_SCRUB_FLOWER_FRAGMENT_DL);
        Actor_Kill(&self->actor);
    }
}
#endif
}
