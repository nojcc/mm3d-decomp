/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Vm/z_en_vm.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, MM3D's animations, which are
 * indices (FUN_0051719c, FUN_0050f550, FUN_0046bf8c), and Actor_Spawn's extra argument (1). func_808CC5C4,
 * func_808CC788 and func_808CCB08 are static: MM3D inlines them. MM3D's steps and timers are scaled to 30 frames a
 * second:
 * - func_808CC490: unk_218 steps by 333 (mm's 0x1F4), and the yaw is yawTowardsPlayer - (unk_218 + shape.rot.y) where
 *   mm's is (yawTowardsPlayer - unk_218) - shape.rot.y; func_808CC5C4 sets unk_214 to 15 (mm's 10).
 * - func_808CC610: func_808CC788 sets unk_214 to 458 (mm's 305).
 * - func_808CCCF0: unk_216 and unk_218 step by 0x5DC * 2 / 3 and 0x9C4 * 2 / 3 as floats (mm's 0x5DC and 0x9C4). */
#include "game/actors/En_Vm/z_en_vm.h"
#include "game/actors/En_Bom/z_en_bom.h"

extern "C" {

static void func_808CC5C4(EnVm* self) {
    FUN_0051719c(&self->skelAnime, ENVM_ANIM_BEAMOS, 2.0f);
    self->unk_214 = 15;
    self->actionFunc = func_808CC610;
}

void func_808CC490(EnVm* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    s16 sp22;
    s16 temp_v0;

    Math_ApproachS(&self->unk_216, 0, 0xA, 0x5DC);
    self->unk_218 -= 333;
    Actor_PlaySfx_Flagged(&self->actor, NA_SE_EN_BIMOS_ROLL_HEAD);

    if (self->actor.xzDistToPlayer <= self->unk_21C) {
        if ((self->actor.playerHeightRel <= 80.0f) && (self->actor.playerHeightRel >= -160.0f)) {
            sp22 = BINANG_SUB(self->actor.yawTowardsPlayer, (self->unk_218 + self->actor.shape.rot.y));

            temp_v0 = Math_Vec3f_Pitch(&self->actor.focus.pos, &player->actor.world.pos);
            if (temp_v0 > 0x1B91) {
                temp_v0 = 0x1B91;
            }

            if ((ABS_ALT(sp22) <= 0x2710) && (temp_v0 >= 0xE38) && (Player_GetMask(play) != PLAYER_MASK_STONE)) {
                func_808CC5C4(self);
            }
        }
    }
}

static void func_808CC788(EnVm* self) {
    Actor_PlaySfx(&self->actor, NA_SE_EN_BIMOS_AIM);
    FUN_0046bf8c(&self->skelAnime, ENVM_ANIM_BEAMOS, 3.0f, 3.0f, 7.0f, ANIMMODE_ONCE, 0.0f);
    self->unk_214 = 458;
    self->unk_220 = 0.06f;
    self->colliderTris.base.atFlags &= ~AT_HIT;
    self->actionFunc = func_808CC820;
}

void func_808CC610(EnVm* self, PlayState* play) {
    static Color_RGBA8 sPrimColor = { 0, 0, 255, 0 };
    static Color_RGBA8 sEnvColor = { 255, 255, 255, 255 };
    Player* player = GET_PLAYER(play);
    s16 sp3A;
    s16 sp38;

    FUN_004cfab0(&self->skelAnime);

    sp38 = Math_Vec3f_Pitch(&self->actor.focus.pos, &player->actor.world.pos);
    sp38 = CLAMP_MAX(sp38, 0x1B91);

    sp3A = BINANG_ADD((s32)((self->unk_21C - self->actor.xzDistToPlayer) * 60.0f), 0xFA0);
    sp3A = CLAMP_MAX(sp3A, 0x1000);

    Math_SmoothStepToS(&self->unk_216, sp38, 10, 0xFA0, 0);

    if ((sp38 < 0xAAA) || (sp3A <= 0)) {
        func_808CC420(self);
    } else if (Math_ScaledStepToS(&self->unk_218, BINANG_SUB(self->actor.yawTowardsPlayer, self->actor.shape.rot.y),
                                  sp3A)) {
        self->unk_214--;
        if (self->unk_214 == 0) {
            EffectSsDeadDd_Spawn(play, &self->unk_228, &gZeroVec3f, &gZeroVec3f, &sPrimColor, &sEnvColor, 150, -25, 16,
                                 20);
            func_808CC788(self);
        }
    }
}

#ifdef NON_MATCHING
// 15 words off, 3 short: the game reads startFrame and stores curFrame each through its own add of &skelAnime and
// branches around them, where this reads and stores at the field's offset from self with two conditional
// instructions. MM3D's beam lasts while unk_214 is at most 450 (mm's 300).
void func_808CC820(EnVm* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    s16 sp32;
    f32 temp_f2;

    if (FUN_004cfab0(&self->skelAnime)) {
        self->skelAnime.curFrame = self->skelAnime.startFrame;
    }

    sp32 = Math_Vec3f_Pitch(&self->actor.focus.pos, &player->actor.world.pos);
    sp32 = CLAMP_MAX(sp32, 0x1B91);

    if (self->colliderTris.base.atFlags & AT_HIT) {
        self->colliderTris.base.atFlags &= ~AT_HIT;
        self->unk_214 = 0;
        if (self->unk_220 > 0.01f) {
            self->unk_220 = 0.01f;
        }
    }

    if ((self->unk_216 < 0xAAA) || (Player_GetMask(play) == PLAYER_MASK_STONE) || (self->unk_214 == 0)) {
        self->unk_214 = 0;
        if (Math_StepToF(&self->unk_220, 0.0f, 0.003f)) {
            self->unk_210 = 0;
            self->unk_224 = 0.0f;
            func_808CC420(self);
        }
    } else {
        self->unk_214--;
        if (self->unk_214 <= 450) {
            Math_ApproachS(&self->unk_218, self->actor.yawTowardsPlayer - self->actor.shape.rot.y, 0xA, 0xDAC);
            Math_ApproachS(&self->unk_216, sp32, 0xA, 0xDAC);

            temp_f2 = Math_Vec3f_DistXYZ(&self->actor.focus.pos, &player->actor.world.pos) + 40.0f;
            if (self->unk_224 < temp_f2) {
                Math_StepToF(&self->unk_224, temp_f2, 40.0f);
            }

            Math_StepToF(&self->unk_220, 0.01f, 0.012f);
            CollisionCheck_SetAT(play, &play->colChkCtx, &self->colliderTris.base);

            if (self->unk_210 == 0) {
                self->unk_210 = 1;
            }
        }
    }
}
#endif

static void func_808CCB08(EnVm* self) {
    FUN_0050f550(&self->skelAnime, ENVM_ANIM_BEAMOS);
    self->unk_214 = -1;
    self->actionFunc = func_808CCB50;
}

void func_808CCAA4(EnVm* self, PlayState* play) {
    Math_ApproachS(&self->unk_216, 0, 0xA, 0x5DC);
    FUN_004cfab0(&self->skelAnime);
    if (self->unk_214 == 0) {
        func_808CCB08(self);
    } else {
        self->unk_214--;
    }
}

void func_808CCCF0(EnVm* self, PlayState* play) {
    self->unk_216 += 0x5DC * 2.0f / 3.0f;
    self->unk_218 += 0x9C4 * 2.0f / 3.0f;
    Actor_MoveWithGravity(&self->actor);
    Actor_UpdateBgCheckInfo(play, &self->actor, 30.0f, 20.0f, 40.0f,
                            UPDBGCHECKINFO_FLAG_1 | UPDBGCHECKINFO_FLAG_2 | UPDBGCHECKINFO_FLAG_4);

    self->unk_214--;
    if (self->unk_214 == 1) {
        EnBom* bomb =
            (EnBom*)Actor_Spawn(&play->actorCtx, play, ACTOR_EN_BOM, self->actor.world.pos.x, self->actor.world.pos.y,
                                self->actor.world.pos.z, BOMB_EXPLOSIVE_TYPE_BOMB, 0, 0x6FF, BOMB_TYPE_BODY, 1);

        if (bomb != NULL) {
            bomb->timer = 0;
        }
    } else if (self->unk_214 == 0) {
        Item_DropCollectibleRandom(play, &self->actor, &self->actor.world.pos, 0xB0);
        Actor_Kill(&self->actor);
    }
}
}
