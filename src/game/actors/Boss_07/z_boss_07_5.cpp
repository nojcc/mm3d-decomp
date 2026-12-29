/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Boss_07/z_boss_07.c.
 * Boss07_Wrath_SetupAttack. `this` is `self`. MM3D differs:
 * - a third argument, unless it is -1, replaces the chosen sub-action (0x3047A8);
 * - sREG(76), unless it is 0, replaces the chosen sub-action with sREG(76) - 1 (0x304788 to 0x3047A4);
 * - the animations are indices, played by FUN_00515538 with their last frame from FUN_00240c08 (0x3047E0);
 * - Boss07_RandXZ is static here: the game inlines it. It uses
 *   FUN_00226120 and Mtx_MultVecZ on a matrix of its own (0x3048B8). */
#include "game/actors/Boss_07/z_boss_07.h"
#include "z3Dmath.h"
#include "z3Dregs.h"

extern "C" {

static void Boss07_RandXZ(Vec3f* dst, f32 length) {
    MtxF mtx;

    FUN_00226120(&mtx, MTXMODE_NEW, Rand_ZeroFloat(2 * M_PIf));
    Mtx_MultVecZ(&mtx, length, dst);
}

void Boss07_Wrath_SetupAttack(Boss07* self, PlayState* play, s32 arg2) {
    Player* player = GET_PLAYER(play);

    self->actionFunc = FUN_00562158;
    self->timers[1] = 0;

    if (player->stateFlags3 & PLAYER_STATE3_100) {
        self->subAction = MAJORAS_WRATH_ATTACK_SUB_ACTION_SPIN_ATTACK;
    } else if (self->actor.xzDistToPlayer <= 300.0f) {
        if (self->actor.xzDistToPlayer <= 200.0f) {
            self->subAction = MAJORAS_WRATH_ATTACK_SUB_ACTION_KICK;
        } else {
            self->subAction = MAJORAS_WRATH_ATTACK_SUB_ACTION_SPIN_ATTACK;
        }
    } else {
        self->subAction = Rand_ZeroFloat(MAJORAS_WRATH_ATTACK_SUB_ACTION_WHIP_ATTACK_MAX - 0.01f);

        if (((s8)self->actor.colChkInfo.health >= 28) &&
            ((self->subAction == MAJORAS_WRATH_ATTACK_SUB_ACTION_FLURRY) ||
             (self->subAction == MAJORAS_WRATH_ATTACK_SUB_ACTION_DOUBLE_WHIP))) {
            self->subAction = MAJORAS_WRATH_ATTACK_SUB_ACTION_QUICK_WHIP;
        }
    }

    if (sREG(76) != 0) {
        self->subAction = sREG(76) - 1;
    }

    if (arg2 != -1) {
        self->subAction = arg2;
    }

    switch (self->subAction) {
        case MAJORAS_WRATH_ATTACK_SUB_ACTION_QUICK_WHIP:
            FUN_00515538(&self->skelAnime, gMajorasWrathShortSingleWhipAttackAnim, -5.0f);
            self->animEndFrame = FUN_00240c08(&self->skelAnime, gMajorasWrathShortSingleWhipAttackAnim);
            break;

        case MAJORAS_WRATH_ATTACK_SUB_ACTION_FLURRY:
            FUN_00515538(&self->skelAnime, gMajorasWrathWhipFlurryAttackAnim, -5.0f);
            self->animEndFrame = FUN_00240c08(&self->skelAnime, gMajorasWrathWhipFlurryAttackAnim);
            break;

        case MAJORAS_WRATH_ATTACK_SUB_ACTION_DOUBLE_WHIP:
            FUN_00515538(&self->skelAnime, gMajorasWrathDoubleWhipAttackAnim, -5.0f);
            self->animEndFrame = FUN_00240c08(&self->skelAnime, gMajorasWrathDoubleWhipAttackAnim);
            break;

        case MAJORAS_WRATH_ATTACK_SUB_ACTION_LONG_WHIP:
            FUN_00515538(&self->skelAnime, gMajorasWrathLongSingleWhipAttackAnim, -5.0f);
            self->animEndFrame = FUN_00240c08(&self->skelAnime, gMajorasWrathLongSingleWhipAttackAnim);
            break;

        case MAJORAS_WRATH_ATTACK_SUB_ACTION_SPIN_ATTACK:
            FUN_00515538(&self->skelAnime, gMajorasWrathSpinAttackAnim, -5.0f);
            self->animEndFrame = FUN_00240c08(&self->skelAnime, gMajorasWrathSpinAttackAnim);
            Boss07_RandXZ(&self->targetPos, 650.0f);
            self->speedToTarget = 0.0f;
            break;

        case MAJORAS_WRATH_ATTACK_SUB_ACTION_TAUNT:
            FUN_00515538(&self->skelAnime, gMajorasWrathTauntAnim, -5.0f);
            self->animEndFrame = FUN_00240c08(&self->skelAnime, gMajorasWrathTauntAnim);
            break;

        case MAJORAS_WRATH_ATTACK_SUB_ACTION_THREE_HIT:
            FUN_00515538(&self->skelAnime, gMajorasWrathThreeAttackComboAnim, -5.0f);
            self->animEndFrame = FUN_00240c08(&self->skelAnime, gMajorasWrathThreeAttackComboAnim);
            break;

        case MAJORAS_WRATH_ATTACK_SUB_ACTION_KICK:
            FUN_00515538(&self->skelAnime, gMajorasWrathKickAnim, -5.0f);
            self->animEndFrame = FUN_00240c08(&self->skelAnime, gMajorasWrathKickAnim);
            break;

        default:
            break;
    }

    self->frameCounter = 0;
}
}
