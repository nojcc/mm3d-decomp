/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Dekunuts/z_en_dekunuts.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's animation calls:
 * SkelAnime_Update is FUN_004cfab0, Animation_OnFrame(skel, 0.0f) is FUN_004cfac0(skel, 0.0f, 2/3), and the burrow
 * animation is an index (FUN_00515538). func_808BDC9C and func_808BE1CC are static: MM3D inlines them. In
 * func_808BDFB8 the burrow branch stores speed before mass and flags (mm's: last); func_808BE1CC plays the panting
 * animation by index (FUN_00512ba4), stores speed before unk_190, and sets unk_190 to 5 (mm's 3). */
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
}
