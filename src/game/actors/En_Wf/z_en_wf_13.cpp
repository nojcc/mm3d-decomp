/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Wf/z_en_wf.c.
 * func_80991040, func_80991280 (with func_80991738 inlined), func_80991738, func_809924EC (with func_809926D0 and
 * func_8099223C inlined) and EnWf_Draw. `this` is `self`. FUN_003796bc, mm's func_80990F50, is NON_MATCHING.
 * FUN_0030b5d0 is mm's func_80991200 and FUN_002ff744 its func_80991C04. MM3D's:
 * - func_80990FC8 (inlined into FUN_003796bc) sets unk_2A0 to 8 (0x37972C; mm's 5).
 * - SkelAnime_Update is FUN_004cfab0 (0x26FC58, 0x56B86C, 0x277AE8), Animation_Change is FUN_0046bf8c (0x277B98),
 *   Animation_MorphToPlayOnce is FUN_00515538 (0x277CB4) and the animations are numbers.
 * - func_80991040 grows by 0.125f and 8.75f a frame (0x26FC10, 0x26FC1C; mm's 0.2f and 14.0f), and the last scale is
 *   copied through a core register (0x26FC68), hence CopyF32.
 * - func_80991280 adds unk_29E to the rotation before it subtracts them (0x56B88C).
 * - func_809924EC scales unk_2A0 by 3 / 2, rounded, from an s16 (0x277C70 to 0x277C88), and unk_298 is 45 (0x277C60;
 *   mm's 30). func_809926D0 is external as in mm (symbols/removed.csv) and reads the last frame with FUN_00240c08
 *   (0x277B74).
 * - EnWf_Draw fades the model by unk_1004 of 15 in the action FUN_00553df0 (0x36A67C to 0x36A6EC) and tells
 *   SkelAnime_DrawOpa so (0x36A714), draws through the model matrix, and sets the eyes with faceAnims (0x36A734,
 *   0x36A740), without mm's choice of eye textures by params. thisx is the actor in every call that takes it whole. */
#include "game/actors/En_Wf/z_en_wf.h"

extern "C" {

#ifdef NON_MATCHING
void func_80990FC8(EnWf* self) {
    FUN_0046bf8c(&self->skelAnime, EN_WF_ANIM_REAR_UP_FALL_OVER, 0.5f, 0.0f, 7.0f, ANIMMODE_ONCE_INTERP, 0.0f);
    self->unk_2A0 = 8;
    self->actor.flags |= ACTOR_FLAG_ATTENTION_ENABLED;
    self->actionFunc = func_80991040;
}

// 2 words off: the game compares 240.0f with unk_2A8 (0x3796F4, 0x3796F8), armcc the other way round.
void FUN_003796bc(EnWf* self, PlayState* play) {
    f32 phi_f2 = 240.0f;

    if (self->unk_2A0 != 0) {
        self->unk_2A0--;
    }

    if (self->unk_2A0 <= 0) {
        if (self->unk_2A8 < 240.0f) {
            phi_f2 = self->unk_2A8;
        }

        if (self->actor.xzDistToPlayer < phi_f2) {
            func_80990FC8(self);
        }
    }
}
#endif

void func_80991040(EnWf* self, PlayState* play) {
    if (self->unk_2A0 != 0) {
        self->actor.scale.y += self->actor.scale.x * 0.125f;
        Math_StepToF(&self->actor.shape.shadowScale, 70.0f, 8.75f);
        self->unk_2A0--;
        if (self->unk_2A0 == 0) {
            Actor_PlaySfx(&self->actor, NA_SE_EN_WOLFOS_APPEAR);
        }
    } else if (FUN_004cfab0(&self->skelAnime)) {
        CopyF32(&self->actor.scale.y, &self->actor.scale.x);
        FUN_0030b5d0(self);
    }
}

void func_80991280(EnWf* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    s16 temp_v0;
    s32 phi_v1;

    FUN_004cfab0(&self->skelAnime);
    if (self->unk_298 != 0) {
        temp_v0 = self->actor.yawTowardsPlayer - (self->actor.shape.rot.y + self->unk_29E);
        if (ABS_ALT(temp_v0) > 0x2000) {
            self->unk_298--;
            return;
        }
        self->unk_298 = 0;
    }

    if (!func_8099408C(play, self) && !func_80990948(play, self, false)) {
        phi_v1 = ABS_ALT(BINANG_SUB(player->actor.shape.rot.y, self->actor.shape.rot.y));
        if ((self->actor.xzDistToPlayer < 80.0f) && (player->meleeWeaponState != PLAYER_MELEE_WEAPON_STATE_0) &&
            (phi_v1 >= 0x1F40)) {
            self->actor.shape.rot.y = self->actor.yawTowardsPlayer;
            self->actor.world.rot.y = self->actor.yawTowardsPlayer;
            func_80991948(self);
        } else {
            self->unk_2A0--;
            if (self->unk_2A0 == 0) {
                if (Actor_IsFacingPlayer(&self->actor, 0x1555)) {
                    if (Rand_ZeroOne() > 0.3f) {
                        func_80991438(self);
                    } else {
                        func_80991948(self);
                    }
                } else {
                    func_80991738(self);
                }

                if (self->unk_2A2 == 0) {
                    Actor_PlaySfx(&self->actor, NA_SE_EN_WOLFOS_CRY);
                }
            }
        }
    }
}

void func_80991738(EnWf* self) {
    Animation_MorphToLoop(&self->skelAnime, EN_WF_ANIM_SIDESTEP, -4.0f);
    self->actionFunc = func_8099177C;
}

void func_809926D0(EnWf* self);

void func_809924EC(EnWf* self, PlayState* play) {
    s16 sp26;

    if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND_TOUCH) {
        self->actor.speed = 0.0f;
    }

    if ((self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) && (self->actor.speed < 0.0f)) {
        self->actor.speed += 0.05f;
    }

    Math_ScaledStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 0xBB8);

    if (FUN_004cfab0(&self->skelAnime)) {
        sp26 = self->actor.wallYaw - self->actor.shape.rot.y;

        if (func_80990948(play, self, false)) {
            return;
        }

        if ((self->actor.bgCheckFlags & BGCHECKFLAG_WALL) && (ABS_ALT(sp26) < 0x2EE0) &&
            (self->actor.xzDistToPlayer < 120.0f)) {
            func_809926D0(self);
        } else if (!func_8099408C(play, self)) {
            if ((self->actor.xzDistToPlayer <= 80.0f) && !Actor_OtherIsTargeted(play, &self->actor) &&
                ((play->gameplayFrames % 8) != 0)) {
                FUN_002ff744(self);
            } else if (Rand_ZeroOne() > 0.5f) {
                FUN_0030b5d0(self);
                self->unk_2A0 = (s16)((s32)Rand_ZeroFloat(5.0f) + 5) * 3.0f / 2.0f + 0.5f;
                self->unk_298 = 45;
            } else {
                func_8099223C(self);
            }
        }
    }
}

void func_809926D0(EnWf* self) {
    self->collider2.base.acFlags &= ~AC_ON;
    FUN_0046bf8c(&self->skelAnime, EN_WF_ANIM_BACKFLIP, -1.0f, FUN_00240c08(&self->skelAnime, EN_WF_ANIM_BACKFLIP),
                 0.0f, ANIMMODE_ONCE, -3.0f);
    self->unk_2A0 = 0;
    self->actor.speed = 6.5f;
    self->actor.velocity.y = 15.0f;
    Actor_PlaySfx(&self->actor, NA_SE_EN_TEKU_JUMP);
    self->actor.world.rot.y = self->actor.shape.rot.y;
    self->actionFunc = func_80992784;
}

void EnWf_Draw(Actor* thisx, PlayState* play) {
    EnWf* self = (EnWf*)thisx;

    if (self->actionFunc != FUN_003796bc) {
        s32 fading = false;

        if (self->actionFunc == FUN_00553df0) {
            f32 alpha = self->unk_1004 * (1.0f / 15.0f);
            if (alpha < 1.0f) {
                FUN_001e4d54(FUN_001f26c8(self->skelAnime.model), 4);
                FUN_005e7cdc(FUN_001f26c8(self->skelAnime.model), 4, 0.0f, 0.0f, 0.0f, alpha);
                FUN_001b6518(FUN_001f26c8(self->skelAnime.model), 1);
                fading = true;
            }
        }

        if (!fading) {
            FUN_001b6538(FUN_001f26c8(self->skelAnime.model), 4);
        }

        SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, (void*)FUN_002c11bc, FUN_002c128c, thisx, fading);
        self->faceAnims.FUN_0021b124(0, self->eyeIndex);
        self->faceAnims.FUN_0021b098(play);
        FUN_0043f288(play, thisx, &self->actor.modelMtx, self->bodyPartsPos, WOLFOS_BODYPART_MAX, self->drawDmgEffScale,
                     self->drawDmgEffFrozenSteamScale, self->drawDmgEffAlpha, self->drawDmgEffType);
    }
}
}
