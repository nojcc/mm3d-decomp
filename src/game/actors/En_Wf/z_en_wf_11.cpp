/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Wf/z_en_wf.c.
 * func_8099149C, func_809919F4 (FUN_0055e6f0) and func_809928CC (FUN_002a4a60), with func_8099223C and func_80990E4C
 * inlined. `this` is `self`; FUN_0030b5d0 is mm's func_80991200 and FUN_002ff744 its func_80991C04. MM3D's: the
 * footstep's frame is tested at 2/3 speed (0x2A6564, 0x55E7B8). FUN_0055e6f0 adds unk_29A to the yaw before it
 * subtracts them from the wall's (0x55E788), and its timer is 3/2 of mm's, rounded (0x55E8F4 to 0x55E930).
 * FUN_002a4a60's timer is 15 (0x2A4AE0; mm's 10). */
#include "game/actors/En_Wf/z_en_wf.h"

extern "C" {

static void func_8099223C(EnWf* self) {
    self->collider2.base.acFlags &= ~AC_ON;
    FUN_00515538(&self->skelAnime, EN_WF_ANIM_BACKFLIP, -3.0f);
    self->unk_2A0 = 0;
    self->actor.speed = -6.0f;
    self->actor.shape.rot.y = self->actor.yawTowardsPlayer;
    self->actor.world.rot.y = self->actor.yawTowardsPlayer;
    Actor_PlaySfx(&self->actor, NA_SE_EN_TEKU_JUMP);
    self->actionFunc = FUN_002f7d0c;
}

static void func_80990E4C(EnWf* self, PlayState* play) {
    if (FUN_004cfac0(&self->skelAnime, 1.0f, 2.0f / 3) && (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND)) {
        func_80990C6C(self, play, 2);
        Actor_PlaySfx(&self->actor, NA_SE_EN_WOLFOS_WALK);
    }
}

void func_8099149C(EnWf* self, PlayState* play) {
    f32 sp2C;
    s32 sp28;
    Player* player = GET_PLAYER(play);

    if (!func_8099408C(play, self)) {
        Math_ScaledStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 0x1F4);
        self->actor.world.rot.y = self->actor.shape.rot.y;
        if (Actor_OtherIsTargeted(play, &self->actor)) {
            sp2C = 150.0f;
        } else {
            sp2C = 0.0f;
        }

        sp28 = ABS_ALT(BINANG_SUB(player->actor.shape.rot.y, self->actor.shape.rot.y));

        if ((self->actor.xzDistToPlayer < (150.0f + sp2C)) && (player->meleeWeaponState != 0) && (sp28 >= 0x1F40)) {
            self->actor.shape.rot.y = self->actor.yawTowardsPlayer;
            self->actor.world.rot.y = self->actor.yawTowardsPlayer;
            if (Rand_ZeroOne() > 0.7f) {
                func_80991948(self);
                return;
            }
        }

        FUN_004cfab0(&self->skelAnime);
        if (!func_80990948(play, self, false)) {
            if (!Actor_IsFacingPlayer(&self->actor, 0x11C7)) {
                if (Rand_ZeroOne() > 0.5f) {
                    func_80991948(self);
                } else {
                    FUN_0030b5d0(self);
                }
            } else if (self->actor.xzDistToPlayer < (90.0f + sp2C)) {
                if (!Actor_OtherIsTargeted(play, &self->actor) &&
                    ((Rand_ZeroOne() > 0.03f) || ((self->actor.xzDistToPlayer <= 80.0f) && (sp28 < 0x38E0)))) {
                    FUN_002ff744(self);
                } else if (Actor_OtherIsTargeted(play, &self->actor) && (Rand_ZeroOne() > 0.5f)) {
                    func_8099223C(self);
                } else {
                    func_80991948(self);
                }
            }

            if (self->unk_2A2 == 0) {
                Actor_PlaySfx(&self->actor, NA_SE_EN_WOLFOS_CRY);
            }

            func_80990E4C(self, play);
        }
    }
}

void FUN_0055e6f0(EnWf* self, PlayState* play) {
    s16 sp26;
    Player* player = GET_PLAYER(play);
    s16 temp_v0;

    Math_ScaledStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer + self->unk_29A, 0x9C4);

    if (!func_8099408C(play, self) && !func_80990948(play, self, false)) {
        self->actor.world.rot.y = self->actor.shape.rot.y;
        sp26 = BINANG_ROT180(player->actor.shape.rot.y + self->unk_29A);
        if (self->actor.bgCheckFlags & BGCHECKFLAG_WALL) {
            temp_v0 = self->actor.wallYaw - (self->actor.yawTowardsPlayer + self->unk_29A);
            if (ABS_ALT(temp_v0) > 0x2EE0) {
                self->unk_29A = -self->unk_29A;
            }
        }

        FUN_004cfab0(&self->skelAnime);
        func_80990E4C(self, play);

        if (self->unk_2A2 == 0) {
            Actor_PlaySfx(&self->actor, NA_SE_EN_WOLFOS_CRY);
        }

        if ((Math_CosS(sp26 - self->actor.shape.rot.y) < -0.85f) && !Actor_OtherIsTargeted(play, &self->actor) &&
            (self->actor.xzDistToPlayer <= 80.0f)) {
            FUN_002ff744(self);
        } else {
            self->unk_2A0--;
            if (self->unk_2A0 == 0) {
                if (Actor_OtherIsTargeted(play, &self->actor) && (Rand_ZeroOne() > 0.5f)) {
                    func_8099223C(self);
                } else {
                    FUN_0030b5d0(self);
                    self->unk_2A0 = (s16)((s32)Rand_ZeroFloat(3.0f) + 1) * 3.0f * 0.5f + 0.5f;
                }
            }
        }
    }
}

void FUN_002a4a60(EnWf* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    s16 sp2A;

    if (FUN_004cfab0(&self->skelAnime)) {
        if (self->unk_2A0 != 0) {
            self->unk_2A0--;
        } else if (func_800BE184(play, &self->actor, 100.0f, 10000, 0x4000, self->actor.shape.rot.y)) {
            if ((player->meleeWeaponAnimation != PLAYER_MWA_JUMPSLASH_START) || ((play->gameplayFrames % 2) != 0)) {
                self->unk_2A0 = 15;
            } else {
                func_8099223C(self);
            }
        } else if (Actor_IsFacingPlayer(&self->actor, 0x4000) && (self->actor.xzDistToPlayer < 60.0f) &&
                   (fabsf(self->actor.playerHeightRel) < 50.0f)) {
            sp2A = player->actor.shape.rot.y - self->actor.shape.rot.y;
            if (!Actor_OtherIsTargeted(play, &self->actor) &&
                (((play->gameplayFrames % 2) != 0) || (ABS_ALT(sp2A) < 0x38E0))) {
                FUN_002ff744(self);
            } else {
                func_80991948(self);
            }
        } else {
            func_80991948(self);
        }
    }
}
}
