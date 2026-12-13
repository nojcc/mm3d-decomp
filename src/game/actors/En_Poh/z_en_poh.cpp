/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Poh/z_en_poh.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's skeleton calls
 * (FUN_004cfab0, FUN_004cfac0, FUN_00512ba4, FUN_004ab850 and FUN_004f7144), its scaled Rand_S16Offset (FUN_001f7488)
 * and its play speed, 1.5 where mm's is 1. func_80B2CF28 turns while unk_18E is past 13 and lunges at 13 where
 * mm's turns from 10 and lunges at 9, sets unk_18E back to 35 where mm's sets 0x17, and sets the play speed to 3
 * (FUN_004f7144) where mm's sets 2. func_80B2C9B8 bobs at 2/3 of mm's angle step per frame (unk_18D * 2.0f / 3.0f
 * * 0x800 where mm's has unk_18D * 0x800) and restarts unk_18D at 48 where mm's restarts it at 32; func_80B2E230 bobs
 * and restarts the same way, offers MM3D's GI_MAX (0xBB), gives the light MM3D's last argument (8), and its inlined
 * func_80B2E3B0 stops the cry at world.pos (mm: projectedPos) and moves on to FUN_00380010 (mm's func_80B2E3F8).
 * func_80B2D7D4 adds the rounded 2/3 step as an s32, which is an add; an s16 step is sxtah.
 * func_80B2E8E0 calls the current action first and counts a frame in unk_190 unless that action is func_80B2DD2C.
 * The lantern colour still comes from the frame while the action is func_80B2D140 and the frame is under 12.
 * func_80B2E180 rises at 2/3 of mm's 2 and, once the light is full, inlines the handoff: the home height is
 * copied with CopyF32, the focus is -10, unk_18E is 300 (mm's 200) and unk_18D is 48 (mm's 32).
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "game/actors/En_Poh/z_en_poh.h"

extern "C" {

struct EnBigpo;
void EnBigpo_AdjustPoAlpha(struct EnBigpo* self, s32 alphaDiff); // 0x2AF040

#ifdef NON_MATCHING
// 2 words short: the game reads the play speed as a float through &skelAnime (add, vldr, vmov) where this loads its
// bits with one ldr.
void func_80B2D140(EnPoh* self, PlayState* play) {
    if (FUN_004cfab0(&self->skelAnime)) {
        self->unk_197 = 255;
        self->unk_190 = FUN_001f7488(700, 300);
        self->actor.flags |= ACTOR_FLAG_ATTENTION_ENABLED;
        func_80B2CB60(self);
    } else if (FUN_004ab850(&self->skelAnime) > 10.0f) {
        self->unk_197 = (FUN_004ab850(&self->skelAnime) - 10.0f) * 0.05f * 255.0f;
    }

    if ((self->skelAnime.playSpeed < 0.5f) && (self->actor.xzDistToPlayer < 280.0f)) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_STALKIDS_APPEAR);
        FUN_004f7144(&self->skelAnime, 1.5f);
    }
}
#endif

#ifdef NON_MATCHING
// 17 words off: the 0 that clears unk_281 and unk_18E is kept in r6 across both branches where the game sets r1 to
// 0 in each. MM3D clears unk_18E first in func_80B2D2C0, and resets the play speed to 1 and unk_281 as it flees, for
// 300 frames (mm's 200).
static void func_80B2D2C0(EnPoh* self) {
    self->unk_18E = 0;
    self->actor.speed = 0.0f;
    self->actor.world.rot.y = self->actor.shape.rot.y;
    self->actor.hintId = TATL_HINT_ID_NONE;
    self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
    self->actionFunc = func_80B2D300;
}

static void func_80B2DAD0(EnPoh* self) {
    Animation_MorphToLoop(&self->skelAnime, (struct AnimationHeader*)5, -5.0f);
    self->skelAnime.playSpeed = 1.0f;
    self->unk_281 = 0;
    self->actor.speed = 5.0f;
    self->actor.world.rot.y = BINANG_ROT180(self->actor.shape.rot.y);
    self->colliderCylinder.base.acFlags |= AC_ON;
    self->unk_18E = 300;
    self->actionFunc = func_80B2DB44;
}

void func_80B2D07C(EnPoh* self, PlayState* play) {
    Math_StepToF(&self->actor.speed, 0.0f, 0.5f);
    if (FUN_004cfab0(&self->skelAnime)) {
        if (self->actor.colChkInfo.health != 0) {
            func_80B2DAD0(self);
        } else {
            func_80B2D2C0(self);
        }
    }
}
#endif

#ifdef NON_MATCHING
// 16 words off, one word short: the game sets r1 to 0 and copies it to r0 for unk_281 and unk_18E, as in
// func_80B2D2C0, where this sets r0 once. MM3D's func_80B2CD14 resets the play speed and unk_281.
static void func_80B2CD14(EnPoh* self) {
    FUN_00512ba4(&self->skelAnime, 2);
    self->skelAnime.playSpeed = 1.0f;
    self->unk_281 = 0;
    self->actionFunc = func_80B2CD64;
    self->unk_18E = 0;
    self->actor.speed = 2.0f;
}

void func_80B2CAA4(EnPoh* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
    if (FUN_004cfac0(&self->skelAnime, 0.0f, 2.0f / 3) && (self->unk_18E != 0)) {
        self->unk_18E--;
    }

    func_80B2C9B8(self, play);

    if (self->actor.xzDistToPlayer < 200.0f) {
        func_80B2CD14(self);
    } else if (self->unk_18E == 0) {
        func_80B2CB60(self);
    }

    if (self->unk_197 == 255) {
        Actor_PlaySfx_Flagged(&self->actor, NA_SE_EN_PO_FLY);
    }
}
#endif
// The rounded 2/3 step is an s32. An s16 step sign-extends (sxtah) where the game adds.
void func_80B2D7D4(EnPoh* self, PlayState* play) {
    if (self->unk_18C != 0) {
        self->unk_18C--;
    }

    self->actor.world.rot.y +=
        (self->unk_192 > 0) ? (s32)(self->unk_192 * 2.0f / 3.0f + 0.5f) : (s32)(self->unk_192 * 2.0f / 3.0f - 0.5f);

    if (self->unk_18C < 24) {
        Math_ScaledStepToS(&self->unk_192, 0, 0x200);
    }

    func_80B2C9B8(self, play);
    self->unk_197 = self->unk_18C * (255.0f / 48.0f);
    if (self->unk_18C == 0) {
        self->unk_190 = FUN_001f7488(100, 50);
        self->colliderCylinder.elem.acDmgInfo.dmgFlags = 0x40001;
        func_80B2CB60(self);
    }
}

#ifdef NON_MATCHING
// 4 words off: the same rounded step as func_80B2D7D4; with the int cast the float registers of the rounding swap.
void func_80B2D980(EnPoh* self, PlayState* play) {
    self->unk_18C++;
    self->actor.world.rot.y -=
        (s32)((self->unk_192 > 0) ? (self->unk_192 * 2.0f / 3.0f + 0.5f) : (self->unk_192 * 2.0f / 3.0f - 0.5f));
    if (self->unk_18C >= 24) {
        Math_ScaledStepToS(&self->unk_192, 0, 0x200);
    }

    func_80B2C9B8(self, play);
    self->unk_197 = self->unk_18C * (255.0f / 48.0f);
    if (self->unk_18C == 48) {
        self->unk_190 = FUN_001f7488(700, 300);
        self->unk_18C = 0;
        self->colliderCylinder.elem.acDmgInfo.dmgFlags = ~0x8340001;
        func_80B2CB60(self);
    }
}
#endif

#ifdef NON_MATCHING
// 13 words off: the game computes self + 0x200 once at the start for unk_18E; here it is formed after the call to
// func_80B2C9B8, which moves play into r5.
void func_80B2DB44(EnPoh* self, PlayState* play) {
    f32 sp24;

    FUN_004cfab0(&self->skelAnime);
    sp24 = Math_SinS(self->unk_18D * 0x800) * 3.0f;
    self->actor.world.pos.x -= sp24 * Math_CosS(self->actor.shape.rot.y);
    self->actor.world.pos.z += sp24 * Math_SinS(self->actor.shape.rot.y);
    Math_ScaledStepToS(&self->actor.world.rot.y, BINANG_ROT180(self->actor.yawTowardsPlayer), 0x71C);
    func_80B2C9B8(self, play);
    self->unk_18E--;
    if ((self->unk_18E == 0) || (self->actor.xzDistToPlayer > 250.0f)) {
        self->actor.world.rot.y = self->actor.shape.rot.y;
        func_80B2CB60(self);
    }
    Actor_PlaySfx_Flagged(&self->actor, NA_SE_EN_PO_AWAY);
}
#endif

void func_80B2CF28(EnPoh* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
    if (FUN_004cfac0(&self->skelAnime, 0.0f, 2.0f / 3)) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_PO_KANTERA);
        if (self->unk_18E != 0) {
            self->unk_18E--;
        }
    }

    func_80B2C9B8(self, play);
    if (self->unk_18E > 13) {
        Math_ScaledStepToS(&self->actor.world.rot.y, self->actor.yawTowardsPlayer, 0xAAA);
    } else if (self->unk_18E == 13) {
        self->actor.speed = 5.0f;
        FUN_004f7144(&self->skelAnime, 3.0f);
    } else if (self->unk_18E == 0) {
        func_80B2CB60(self);
        self->unk_18E = 35;
    }
}

void func_80B2C9B8(EnPoh* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    Math_StepToF(&self->actor.world.pos.y, player->actor.world.pos.y, 1.0f);
    self->actor.world.pos.y += 2.5f * Math_SinS(self->unk_18D * 2.0f / 3.0f * 0x800);
    if (self->unk_18D != 0) {
        self->unk_18D--;
    }

    if (!self->unk_18D) {
        self->unk_18D = 48;
    }
}

#ifdef NON_MATCHING
// 2 words off: in the inlined func_80B2CEC8 the game loads speed's 0.0f into s0 (free after the 1.5f play speed);
// armcc loads it into s1. MM3D's func_80B2CEC8 sets the play speed to 1.5 and unk_281, and unk_18E to 18 (mm's 12).
static void func_80B2CEC8(EnPoh* self) {
    Animation_MorphToLoop(&self->skelAnime, (struct AnimationHeader*)3, -6.0f);
    self->skelAnime.playSpeed = 1.5f;
    self->unk_281 = 1;
    self->unk_18E = 18;
    self->actor.speed = 0.0f;
    Actor_PlaySfx(&self->actor, NA_SE_EN_PO_LAUGH);
    self->actionFunc = func_80B2CF28;
}

void func_80B2CD64(EnPoh* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    s16 yawDiff;

    FUN_004cfab0(&self->skelAnime);
    if (self->unk_18E != 0) {
        self->unk_18E--;
    }

    yawDiff = self->actor.yawTowardsPlayer - player->actor.shape.rot.y;
    if (yawDiff > 0x3000) {
        Math_ScaledStepToS(&self->actor.world.rot.y, self->actor.yawTowardsPlayer + 0x3000, 0x71C);
    } else if (yawDiff < -0x3000) {
        Math_ScaledStepToS(&self->actor.world.rot.y, self->actor.yawTowardsPlayer - 0x3000, 0x71C);
    } else {
        Math_ScaledStepToS(&self->actor.world.rot.y, self->actor.yawTowardsPlayer, 0x71C);
    }

    func_80B2C9B8(self, play);

    if (self->actor.xzDistToPlayer > 280.0f) {
        func_80B2CB60(self);
    } else if ((self->unk_18E == 0) && (self->actor.xzDistToPlayer < 140.0f) &&
               !Player_IsFacingActor(&self->actor, 0x2AAA, play)) {
        func_80B2CEC8(self);
    }

    if (self->unk_197 == 255) {
        Actor_PlaySfx_Flagged(&self->actor, NA_SE_EN_PO_FLY);
    }
}
#endif

static void func_80B2E3B0(EnPoh* self) {
    AudioSfx_StopByPosAndId(&self->actor.world.pos, NA_SE_EN_PO_BIG_CRY);
    Actor_PlaySfx(&self->actor, NA_SE_EN_PO_LAUGH);
    self->actionFunc = FUN_00380010;
}

void func_80B2E230(EnPoh* self, PlayState* play) {

    if (Actor_HasParent(&self->actor, play)) {
        Actor_Kill(&self->actor);
        return;
    }

    self->unk_18E--;
    if (self->unk_18E == 0) {
        func_80B2E3B0(self);
        return;
    }

    Actor_OfferGetItem(&self->actor, play, GI_MAX, 35.0f, 60.0f);
    self->actor.world.pos.y = (Math_SinS(self->unk_18D * 2.0f / 3.0f * 0x800) * 5.0f) + self->actor.home.pos.y;
    if (self->unk_18D) {
        self->unk_18D--;
    }

    if (self->unk_18D == 0) {
        self->unk_18D = 48;
    }

    Actor_SetFocus(&self->actor, -10.0f);
    Lights_PointNoGlowSetInfo(&self->lightInfo, self->actor.world.pos.x, self->actor.world.pos.y,
                              self->actor.world.pos.z, 100, 0, 150, self->unk_197 * (40.0f / 51.0f), 8);
}

void func_80B2E180(EnPoh* self, PlayState* play) {
    self->actor.home.pos.y += 2.0f * 2.0f / 3.0f;
    EnBigpo_AdjustPoAlpha((struct EnBigpo*)self, 20);
    if (self->unk_197 == 255) {
        CopyF32(&self->actor.home.pos.y, &self->actor.world.pos.y);
        Actor_SetFocus(&self->actor, -10.0f);
        self->unk_18E = 300;
        self->unk_18D = 48;
        self->actor.flags |= ACTOR_FLAG_ATTENTION_ENABLED;
        self->actionFunc = func_80B2E230;
    }
}

#ifdef NON_MATCHING
// 19 off, one short. The unk_190 increment addresses the field through r1, so the action pointer stays in r0 and
// the second compare does not reload it. The two random colours then swap r0 and r1.
void func_80B2E8E0(EnPoh* self, PlayState* play) {
    self->actionFunc(self, play);
    if (self->actionFunc != func_80B2DD2C) {
        self->unk_190++;
    }

    if ((self->actionFunc == func_80B2D140) && (FUN_004ab850(&self->skelAnime) < 12.0f)) {
        self->unk_198 = self->unk_199 = self->unk_19A = (FUN_004ab850(&self->skelAnime) * 16.66f) + 55.0f;
        self->unk_19B = FUN_004ab850(&self->skelAnime) * 16.666666f;
    } else {
        f32 rand = Rand_ZeroOne();

        self->unk_198 = (s32)(rand * 30.0f) + 225;
        self->unk_199 = (s32)(rand * 100.0f) + 155;
        self->unk_19A = (s32)(rand * 160.0f) + 95;
        self->unk_19B = 200;
    }
}
#endif
}
