/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/code/z_player_lib.c.
 * Player_IsHoldingTwoHandedWeapon (0x22F6B8), out of line; its own unit, as z_player_lib.cpp has a static copy that
 * FUN_0020a72c (MM3D's Player_SetModels) inlines. Player_SetModelGroup (0x1F2AE0) tests `modelAnimType <=
 * PLAYER_ANIMTYPE_2` for mm's `< PLAYER_ANIMTYPE_3`, and calls FUN_0020a72c for Player_SetModels; gPlayerModelTypes
 * is at 0x691C29.
 * func_80123140 (0x1F0F18, OoT's Player_SetBootData): MM3D's boot table has 20 registers a row (REG(20) and REG(48)
 * added), so the Goron and Giant's boots REG(48) cases are gone.
 * Player_InBlockingCsMode (0x226940), out of line, with MM3D's PLAYER_STATE1_200 test; z_player_lib.cpp has a static
 * copy that Player_InCsMode inlines. */
#include "global.h"
#include "z_player_lib.h"
#include "z3Dregs.h"
#include "z3Ditem.h"

extern "C" {

s32 Player_IsHoldingTwoHandedWeapon(Player* player) {
    // Relies on the itemActions for two-handed weapons being contiguous.
    if ((player->heldItemAction >= PLAYER_IA_SWORD_TWO_HANDED) && (player->heldItemAction <= PLAYER_IA_DEKU_STICK)) {
        return true;
    }

    return false;
}

void Player_SetModelGroup(Player* player, s32 modelGroup) {
    player->modelGroup = modelGroup;

    if (modelGroup == PLAYER_MODELGROUP_1) {
        player->modelAnimType = PLAYER_ANIMTYPE_DEFAULT;
    } else {
        player->modelAnimType = gPlayerModelTypes[modelGroup].modelAnimType;
    }

    if (player->modelAnimType <= PLAYER_ANIMTYPE_2) {
        if (((player->transformation != PLAYER_FORM_FIERCE_DEITY) && (player->transformation != PLAYER_FORM_HUMAN)) ||
            (player->currentShield == PLAYER_SHIELD_NONE)) {
            player->modelAnimType = PLAYER_ANIMTYPE_DEFAULT;
        }
    }

    FUN_0020a72c(player, modelGroup);
}

extern s16 D_007AE9E8[][20];

#ifdef NON_MATCHING
// 55 words off. It matches with a ?: in place of mm's if and else, which is steering (CONTRIBUTING section 6).
void func_80123140(PlayState* play, Player* player) {
    s16* bootRegs;
    s32 currentBoots;
    f32 scale;

    if ((player->actor.id == ACTOR_PLAYER) && (player->transformation == PLAYER_FORM_FIERCE_DEITY)) {
        REG(27) = 1200;
    } else {
        REG(27) = 2000;
    }

    currentBoots = player->currentBoots;
    if (currentBoots >= PLAYER_BOOTS_ZORA_UNDERWATER) {
        if (player->stateFlags1 & PLAYER_STATE1_8000000) {
            currentBoots++;
        }
    }

    bootRegs = D_007AE9E8[currentBoots];
    REG(19) = bootRegs[0];
    REG(20) = bootRegs[1];
    REG(30) = bootRegs[2];
    REG(32) = bootRegs[3];
    REG(34) = bootRegs[4];
    REG(35) = bootRegs[5];
    REG(36) = bootRegs[6];
    REG(37) = bootRegs[7];
    REG(38) = bootRegs[8];
    REG(39) = bootRegs[9];
    R_DECELERATE_RATE = bootRegs[10];
    R_RUN_SPEED_LIMIT = bootRegs[11];
    REG(48) = bootRegs[12];
    REG(68) = bootRegs[13]; // gravity
    REG(69) = bootRegs[14];
    IREG(66) = bootRegs[15];
    IREG(67) = bootRegs[16];
    IREG(68) = bootRegs[17];
    IREG(69) = bootRegs[18];
    MREG(95) = bootRegs[19];

    if (play->roomType == ROOM_TYPE_INDOORS) {
        R_RUN_SPEED_LIMIT = 500;
    }

    if ((player->actor.id == ACTOR_PLAYER) && (player->transformation == PLAYER_FORM_FIERCE_DEITY)) {
        scale = 0.015f;
    } else {
        scale = 0.01f;
    }

    Actor_SetScale(&player->actor, scale);
}
#endif

s32 Player_InBlockingCsMode(PlayState* play, Player* player) {
    return (player->stateFlags1 & (PLAYER_STATE1_DEAD | PLAYER_STATE1_200 | PLAYER_STATE1_20000000)) ||
           (player->csAction != PLAYER_CSACTION_NONE) || (play->transitionTrigger == TRANS_TRIGGER_START) ||
           (play->transitionMode != TRANS_MODE_OFF) || (player->stateFlags1 & PLAYER_STATE1_1) ||
           (player->stateFlags3 & PLAYER_STATE3_80) || play->isOverrideInputOn;
}

#ifdef NON_MATCHING
static bool Player_IsGoronOrDeku(Player* player) {
    return (player->transformation == PLAYER_FORM_GORON) || (player->transformation == PLAYER_FORM_DEKU);
}

static s32 Player_ActionToModelGroup(Player* player, s32 itemAction) {
    s32 modelGroup = D_00691BD4[itemAction];

    if (modelGroup == PLAYER_MODELGROUP_ONE_HAND_SWORD) {
        if (player->currentMask == PLAYER_MASK_GIANT) {
            return PLAYER_MODELGROUP_DEFAULT;
        }
        if (Player_IsGoronOrDeku(player)) {
            return PLAYER_MODELGROUP_1;
        }
    }
    return modelGroup;
}

// Player_SetEquipmentData (0x22677C). MM3D's: Player_ActionToModelGroup returns the default group for the Giant's Mask
// (0x226848). 23 words off, registers only.
void Player_SetEquipmentData(PlayState* play, Player* player) {
    if (player->csAction != PLAYER_CSACTION_134) {
        player->currentShield = GET_CUR_EQUIP_VALUE(EQUIP_TYPE_SHIELD);
        if ((player->transformation != PLAYER_FORM_ZORA) || ((player->currentBoots != PLAYER_BOOTS_ZORA_LAND) &&
                                                             (player->currentBoots != PLAYER_BOOTS_ZORA_UNDERWATER))) {
            player->currentBoots = D_00691A44[player->transformation];
        }
        Player_SetModelGroup(player, Player_ActionToModelGroup(player, player->heldItemAction));
        func_80123140(play, player);
        if (player->unk_B62 != 0) {
            player->unk_B62 = 1;
        }
    }
}
#endif
}
