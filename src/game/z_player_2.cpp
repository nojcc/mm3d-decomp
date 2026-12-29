/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_player_actor/z_player.c: more of the player's functions, apart from z_player.cpp's, which
 * armcc would inline here. MM3D's differences:
 * - func_80831010: Player_IsZTargeting is written out, and the first aim also calls FUN_001f59d0 and FUN_002229bc.
 * - Player_OverrideBlureColors: a Deku's trail lasts 12 (mm's 8). D_006908D1 is mm's D_8085CF88.
 * - Player_TryActionInterrupt: the frames left come from FUN_0022dd30. FUN_001dde28 is mm's
 * Player_TryActionHandlerList.
 * - Player_StartCsAction: the cutscene id is unk_11DCE, tested `>= 0` for mm's `> CS_ID_NONE`. FUN_0020d75c is mm's
 *   Player_Action_CsAction. Player_StopCutscene and func_8082DC38 are inlined.
 * - func_8084748C: the frame comes from FUN_0022dd30, the yaw is the third parameter, and the speed is limited with
 *   CLAMP_MAX.
 * - FUN_0020ec38 (mm's func_80835324): the distance comes first in the two products (0x20ECA0, 0x20ECB4), and a fifth
 *   argument goes to unk_11E8E after the animation starts (0x20ECD0).
 * - Player_Action_WaitForPutAway: unchanged; FUN_0022a96c is mm's func_80837BF8. */
#include "global.h"
#include "z3Dregs.h"
#include "grezzo/unk_00729000.h"

extern "C" {

static void func_8082DC38(Player* self) {
    self->stateFlags2 &= ~PLAYER_STATE2_20000;
    self->meleeWeaponState = 0;
    self->meleeWeaponInfo[2].active = false;
    self->meleeWeaponInfo[1].active = false;
    self->meleeWeaponInfo[0].active = false;
}

void Player_OverrideBlureColors(PlayState* play, Player* self, s32 colorType, s32 elemDuration) {
    EffectBlure* blure0 = (EffectBlure*)Effect_GetByIndex(self->meleeWeaponEffectIndex[0]);
    EffectBlure* blure1 = (EffectBlure*)Effect_GetByIndex(self->meleeWeaponEffectIndex[1]);
    s32 i;

    for (i = 0; i < 4; i++) {
        blure0->p1StartColor[i] = D_006908D1[colorType].p1StartColor[i];
        blure0->p2StartColor[i] = D_006908D1[colorType].p2StartColor[i];
        blure0->p1EndColor[i] = D_006908D1[colorType].p1EndColor[i];
        blure0->p2EndColor[i] = D_006908D1[colorType].p2EndColor[i];
        blure1->p1StartColor[i] = D_006908D1[colorType].p1StartColor[i];
        blure1->p2StartColor[i] = D_006908D1[colorType].p2StartColor[i];
        blure1->p1EndColor[i] = D_006908D1[colorType].p1EndColor[i];
        blure1->p2EndColor[i] = D_006908D1[colorType].p2EndColor[i];
    }

    if (self->transformation == PLAYER_FORM_DEKU) {
        elemDuration = 12;
    }
    blure0->elemDuration = elemDuration;
    blure1->elemDuration = elemDuration;
}

bool func_80831010(Player* self, PlayState* play) {
    if ((self->viewMode == PLAYER_VIEW_NONE) || (self->viewMode == PLAYER_VIEW_3)) {
        if (FUN_0022af58(self) || FUN_0022b62c(self) || (self->focusActor != NULL) ||
            (Camera_CheckValidMode(Play_GetCamera(play, CAM_ID_MAIN), CAM_MODE_BOWARROW) == 0)) {
            return true;
        }
        self->viewMode = PLAYER_VIEW_3;
        FUN_001f59d0(&D_00729000);
        FUN_002229bc(play, 1);
    }
    return false;
}

s32 Player_TryActionInterrupt(PlayState* play, Player* self, SkelAnime* skelAnime, f32 frameRange) {
    if (FUN_0022dd30(skelAnime, skelAnime->unk_3C.endFrame - frameRange) >= 0.0f) {
        f32 speedTarget;
        s16 yawTarget;

        if (FUN_001dde28(play, self, D_0068DFFD, true)) {
            return PLAYER_INTERRUPT_NEW_ACTION;
        }

        if (D_0068D59C.upperBodyIsBusy ||
            Player_GetMovementSpeedAndYaw(self, &speedTarget, &yawTarget, SPEED_MODE_CURVED, play)) {
            return PLAYER_INTERRUPT_MOVE;
        }
    }

    return PLAYER_INTERRUPT_NONE;
}

static void Player_StopCutscene(Player* self) {
    if (self->unk_11DCE >= 0) {
        CutsceneManager_Stop(self->unk_11DCE);
        self->unk_11DCE = -1;
    }
}

s32 Player_StartCsAction(PlayState* play, Player* self) {
    if (self->viewMode == PLAYER_VIEW_4) {
        Player_StopCutscene(self);
        self->actor.flags &= ~ACTOR_FLAG_TALK;
        FUN_001d2ec8(play, self, (void*)FUN_0020d75c, 0);

        if (self->cv.haltActorsDuringCsAction) {
            self->stateFlags1 |= PLAYER_STATE1_20000000;
        }
        func_8082DC38(self);

        return true;
    }
    return false;
}

static bool func_8082EF20(Player* self) {
    return (self->stateFlags1 & PLAYER_STATE1_USING_ZORA_BOOMERANG) && (self->unk_ACC != 0);
}

#ifdef NON_MATCHING
// 11 words off: the game takes 1.0f - temp_fv1 before the first test.
s32 func_8083E404(Player* self, f32 arg1, s16 arg2) {
    f32 sp1C = BINANG_SUB(arg2, self->actor.shape.rot.y);
    f32 temp_fv1;

    if (self->focusActor != NULL) {
        FUN_0023a4a8(self, func_800B7128(self) || func_8082EF20(self));
    }

    temp_fv1 = fabsf(sp1C) / 0x8000;
    if (((SQ(temp_fv1) * 50.0f) + 6.0f) < arg1) {
        return 1;
    }

    if ((((1.0f - temp_fv1) * 10.0f) + 6.8f) < arg1) {
        return -1;
    }
    return 0;
}
#endif

void func_8084748C(Player* self, f32* speed, s16 yawTarget, f32 speedTarget) {
    f32 incrStep = FUN_0022dd30(&self->skelAnime, 10.0f);

    *speed = CLAMP_MAX(*speed, (R_RUN_SPEED_LIMIT / 100.0f) * 0.8f);

    if ((0.0f < incrStep) && (incrStep < 16.0f)) {
        incrStep = fabsf(incrStep) * 0.5f;
    } else {
        speedTarget = incrStep = 0.0f;
    }

    Math_AsymStepToF(speed, speedTarget * 0.8f, incrStep, (fabsf(*speed) * 0.02f) + 0.05f);
    Math_ScaledStepToS(&self->yaw, yawTarget, 0x640);
}

void FUN_0020ec38(PlayState* play, Player* self, f32 arg2, s16 arg3, s32 arg4) {
    FUN_001d2ec8(play, self, (void*)FUN_001fad04, 0);
    FUN_0020bea8(play, self);

    self->unk_11DCE = CS_ID_NONE;
    self->av1.actionVar1 = 1;
    self->av2.actionVar2 = 1;

    self->unk_3A0.x = self->actor.world.pos.x + arg2 * Math_SinS(arg3);
    self->unk_3A0.z = self->actor.world.pos.z + arg2 * Math_CosS(arg3);

    FUN_0022c284(play, self, Player_GetIdleAnim(self));
    self->unk_11E8E = arg4;
}

void Player_Action_WaitForPutAway(Player* self, PlayState* play) {
    s32 upperBodyIsBusy;

    self->stateFlags2 |= (PLAYER_STATE2_20 | PLAYER_STATE2_40);
    if (self->afterPutAwayFunc == FUN_0022a96c) {
        self->stateFlags2 |= PLAYER_STATE2_1;
    }

    PlayerAnimation_Update(play, &self->skelAnime);
    func_8083249C(self);

    upperBodyIsBusy = FUN_001df294(self, play);

    if (((self->stateFlags1 & PLAYER_STATE1_CARRYING_ACTOR) && (self->heldActor != NULL) &&
         (self->getItemId == GI_NONE)) ||
        !upperBodyIsBusy) {
        self->afterPutAwayFunc(play, self);
    }
}
}
