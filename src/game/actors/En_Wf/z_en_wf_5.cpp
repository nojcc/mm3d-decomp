/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Wf/z_en_wf.c: func_80990C6C and func_8099408C, apart from their callers in the other
 * files. MM3D's differences: sAccel is built at run time on first use (Vec3fCtor; mm's is constant data); the
 * animations are indices; the block lasts 15 frames (mm's 10), set after the speed (mm: before it); and the yaw adds
 * unk_29E to the actor's own before the difference (mm takes one after the other). FUN_004f2f14 is mm's func_800B0F18,
 * FUN_00515538 its Animation_MorphToPlayOnce, FUN_0046bf8c its Animation_Change, FUN_00240c08 its
 * Animation_GetLastFrame; FUN_002f7d0c and FUN_002a4a60 are its func_809922B4 and func_809928CC. func_8099223C and
 * func_8099282C are inlined.
 * FUN_0055b904 is mm's func_80991C80 and FUN_00553df0 its func_80992E0C. MM3D's, in FUN_0055b904: the two frames are
 * variables (0x55B9D8, 0x55BA0C), animation 7 also ends past frame 19 (0x55B9E4 to 0x55BA78), and the turn and the
 * timers are for 30 frames a second (0x55BA9C, 0x55BB88). In FUN_00553df0: D_809942F0 is built on first use (0x553E08),
 * unk_1004 counts down once the animation has ended, with more flames above 7, before the drop (0x553E98 to 0x553FA4),
 * the timer is 38 (0x553FAC; mm's 25), and the flames come every 8th frame (0x553FD8).
 * FUN_004b4e44 takes 49 (0x553FB8; mm's 36), and func_800B3030 an 11 more (0x553F88). */
#include "game/actors/En_Wf/z_en_wf.h"

extern "C" {

void func_80990C6C(EnWf* self, PlayState* play, s32 arg2) {
    static Vec3fCtor sAccel(0.0f, 0.1f, 0.0f);
    static Color_RGBA8 D_809942E8 = { 185, 140, 70, 255 };
    static Color_RGBA8 D_809942EC = { 255, 255, 255, 255 };
    s32 i;
    Vec3f pos;
    u32 floorType;
    Color_RGBA8* phi_s1;
    s16 phi_s6;

    if (self->actor.floorPoly != NULL) {
        floorType = SurfaceType_GetFloorType(&play->colCtx, self->actor.floorPoly, self->actor.floorBgId);

        if (floorType != FLOOR_TYPE_5) {
            if ((floorType == FLOOR_TYPE_15) || (floorType == FLOOR_TYPE_14)) {
                phi_s1 = &D_809942EC;
                phi_s6 = Rand_ZeroFloat(150.0f) + 350.0f;
                arg2 += 2;
            } else {
                phi_s1 = &D_809942E8;
                phi_s6 = Rand_ZeroFloat(100.0f) + 250.0f;
            }

            for (i = 0; i < arg2; i++) {
                pos.x = Rand_CenteredFloat(50.0f) + self->actor.world.pos.x;
                pos.y = Rand_ZeroFloat(5.0f) + self->actor.world.pos.y;
                pos.z = Rand_CenteredFloat(50.0f) + self->actor.world.pos.z;
                FUN_004f2f14(play, &pos, &gZeroVec3f, &sAccel, phi_s1, phi_s1, phi_s6, 5, Rand_ZeroFloat(5.0f) + 14.0f);
            }
        }
    }
}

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

static void func_8099282C(EnWf* self) {
    self->collider2.base.acFlags |= AC_ON;
    self->collider1.base.atFlags &= ~AT_ON;
    self->actor.speed = 0.0f;
    self->unk_2A0 = 15;
    FUN_0046bf8c(&self->skelAnime, EN_WF_ANIM_BLOCK, -1.0f, FUN_00240c08(&self->skelAnime, EN_WF_ANIM_BLOCK), 0.0f, 2,
                 -2.0f);
    self->actionFunc = FUN_002a4a60;
}

s32 func_8099408C(PlayState* play, EnWf* self) {
    Actor* temp_v0 = func_800BC270(play, &self->actor, 80.0f, 0x138B0);
    s16 temp_v1;

    if (temp_v0 != NULL) {
        temp_v1 = Actor_WorldYawTowardActor(&self->actor, temp_v0) - (self->actor.shape.rot.y + self->unk_29E);
        if (ABS_ALT(temp_v1) < 0x3000) {
            if (Rand_ZeroOne() < 0.5f) {
                func_8099223C(self);
            } else {
                func_8099282C(self);
            }
            return true;
        }
    }
    return false;
}

#ifdef NON_MATCHING
// About 45 words off: the game extends the turn's value twice (0x55BAF0 to 0x55BB00), and has other float registers
// (0x55BA8C).
static inline s32 EnWf_Step30Fps(s16 value) {
    return (value > 0) ? (s32)(value * 2.0f / 3.0f + 0.5f) : (s32)(value * 2.0f / 3.0f - 0.5f);
}

void FUN_0055b904(EnWf* self, PlayState* play) {
    static f32 DAT_00687198 = 15.0f;
    static f32 DAT_0068719c = 19.0f;
    Player* player = GET_PLAYER(play);
    s32 sp30;
    s32 onAnim15thFrame;
    s32 pastFrame;
    s16 sp2A;

    sp2A = BINANG_SUB(player->actor.shape.rot.y, self->actor.shape.rot.y);
    sp30 = ABS_ALT(BINANG_SUB(self->actor.yawTowardsPlayer, self->actor.shape.rot.y));

    self->actor.speed = 0.0f;

    if (((FUN_004ab850(&self->skelAnime) >= 9.0f) && (FUN_004ab850(&self->skelAnime) < 13.0f)) ||
        ((FUN_004ab850(&self->skelAnime) >= 17.0f) && (FUN_004ab850(&self->skelAnime) < 20.0f))) {
        if (!(self->collider1.base.atFlags & AT_ON)) {
            Actor_PlaySfx(&self->actor, NA_SE_EN_WOLFOS_ATTACK);
        }
        self->collider1.base.atFlags |= AT_ON;
    } else {
        self->collider1.base.atFlags &= ~AT_ON;
    }

    onAnim15thFrame = FUN_004cfac0(&self->skelAnime, DAT_00687198, 2.0f / 3.0f);

    pastFrame = false;
    if ((self->skelAnime.unk_3C.animation == EN_WF_ANIM_SLASH) && (FUN_004ab850(&self->skelAnime) > DAT_0068719c)) {
        pastFrame = true;
    }

    if ((onAnim15thFrame && !Actor_IsTargeted(play, &self->actor) &&
         (!Actor_IsFacingPlayer(&self->actor, 0x2000) || (self->actor.xzDistToPlayer >= 100.0f))) ||
        FUN_004cfab0(&self->skelAnime) || pastFrame) {
        if (!onAnim15thFrame && (self->unk_2A0 != 0)) {
            self->actor.shape.rot.y +=
                EnWf_Step30Fps(TRUNCF_BINANG(0xCCC * (1.5f + ((EnWf_Step30Fps(self->unk_2A0) - 4) * 0.4f))));
            func_80990C6C(self, play, 1);
            self->unk_2A0--;
        } else if (!Actor_IsFacingPlayer(&self->actor, 0x1554) && !onAnim15thFrame) {
            FUN_0030b5d0(self);
            self->unk_2A0 = (s16)((s32)Rand_ZeroFloat(5.0f) + 5) * 3.0f / 2.0f + 0.5f;
            if (sp30 > 0x32C8) {
                self->unk_298 = 11;
            }
        } else if ((Rand_ZeroOne() > 0.7f) || (self->actor.xzDistToPlayer >= 120.0f)) {
            FUN_0030b5d0(self);
            self->unk_2A0 = (s16)((s32)Rand_ZeroFloat(5.0f) + 5) * 3.0f / 2.0f + 0.5f;
        } else {
            self->actor.world.rot.y = self->actor.yawTowardsPlayer;
            if (Rand_ZeroOne() > 0.7f) {
                func_80992A74(self, play);
            } else if (ABS_ALT(sp2A) < 0x2711) {
                if (sp30 >= 0x3E81) {
                    self->actor.world.rot.y = self->actor.yawTowardsPlayer;
                    func_80991948(self);
                } else {
                    func_80990948(play, self, true);
                }
            } else {
                func_80991948(self);
            }
        }
    }
}
#endif

void FUN_00553df0(EnWf* self, PlayState* play) {
    static Vec3fCtor D_809942F0(0.0f, 0.5f, 0.0f);

    if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND_TOUCH) {
        self->actor.speed = 0.0f;
    }

    if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
        Math_StepToF(&self->actor.speed, 0.0f, 0.5f);
    }

    if (FUN_004cfab0(&self->skelAnime)) {
        self->unk_1004--;
        if (self->unk_1004 <= 0) {
            if (self->unk_295) {
                Item_DropCollectibleRandom(play, &self->actor, &self->actor.world.pos, 0x70);
            } else {
                Item_DropCollectibleRandom(play, &self->actor, &self->actor.world.pos, 0x60);
            }
            Actor_Kill(&self->actor);
        } else if (self->unk_1004 > 7) {
            s32 i;
            Vec3f sp60;

            self->unk_2A0--;

            if ((play->gameplayFrames % 8) == 0) {
                for (i = (38 - self->unk_2A0) >> 1; i >= 0; i--) {
                    sp60.x = Rand_CenteredFloat(60.0f) + self->actor.world.pos.x;
                    sp60.z = Rand_CenteredFloat(60.0f) + self->actor.world.pos.z;
                    sp60.y = Rand_CenteredFloat(50.0f) + (self->actor.world.pos.y + 20.0f);
                    func_800B3030(play, &sp60, &D_809942F0, &D_809942F0, 100, 0, 2, 11);
                }
            }

            Actor_PlaySfx_Flagged(&self->actor, NA_SE_EN_COMMON_EXTINCT_LEV);
        }
    } else {
        s32 i;
        Vec3f sp60;

        if (self->unk_2A0 == 38) {
            FUN_004b4e44(play, &self->actor.world.pos, 49, NA_SE_EN_COMMON_EXTINCT_LEV);
        }

        self->unk_2A0--;

        if ((play->gameplayFrames % 8) == 0) {
            for (i = (38 - self->unk_2A0) >> 1; i >= 0; i--) {
                sp60.x = Rand_CenteredFloat(60.0f) + self->actor.world.pos.x;
                sp60.z = Rand_CenteredFloat(60.0f) + self->actor.world.pos.z;
                sp60.y = Rand_CenteredFloat(50.0f) + (self->actor.world.pos.y + 20.0f);
                func_800B3030(play, &sp60, &D_809942F0, &D_809942F0, 100, 0, 2, 11);
            }
        }

        Actor_PlaySfx_Flagged(&self->actor, NA_SE_EN_COMMON_EXTINCT_LEV);
    }
}
}
