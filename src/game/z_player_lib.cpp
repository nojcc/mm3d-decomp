/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_player_lib.c. Function bodies unchanged but for
 * what follows. func_80122F28 has `doorType < PLAYER_DOORTYPE_NONE` for mm's `<= PLAYER_DOORTYPE_TALKING`, and the
 * second argument to CutsceneManager_Queue (0). Player_InBlockingCsMode is static here (MM3D inlines it into
 * Player_InCsMode). FUN_0020a72c (NON_MATCHING) is MM3D's Player_SetModels, with
 * Player_SetModelsForHoldingShield, Player_IsHoldingTwoHandedWeapon and Player_IsGoronOrDeku inlined; its shield test
 * reads `itemAction < PLAYER_IA_NONE` for mm's `<= PLAYER_IA_MINUS1`, and the player's display list groups are
 * pointers (sPlayerDListGroups[type] + D_801F59E0). FUN_001f5494 is mm's Player_MaskIdToItemId, unchanged; its table
 * sMaskItemIds is at 0x6921E0. Player_GetEnvironmentalHazard (0x1E806C) reads play->roomEnvironmentType (0x1E8078)
 * and shows no text when play->unk_0AAC's bit 0 is set, which it reads only if play isn't NULL (0x1E80F0 to 0x1E8104);
 * its table sEnvHazardTextTriggers, at 0x6921F8, holds mm's values. FUN_0020d8ec (0x20D8EC) is mm's func_80126AB4: it
 * puts the melee weapon's three points through mtx into dest (0x20D990, 0x20D9CC), where mm returns the points, and has
 * points of its own for the Giant's Mask (0x20D91C, 0x20D9F8). D_00691FA4 and D_00691FC8 hold the values of mm's
 * D_801C0994 and D_801C09B8. */
#include "global.h"

extern "C" {

s32 Player_GetMask(PlayState* play) {
    Player* player = GET_PLAYER(play);

    return player->currentMask;
}

u8 FUN_001f5494(s32 maskIdMinusOne) {
    return sMaskItemIds[maskIdMinusOne];
}

bool func_80123590(PlayState* play, Actor* actor) {
    Player* player = GET_PLAYER(play);

    if ((player->stateFlags1 & PLAYER_STATE1_CARRYING_ACTOR) && (player->heldActor == actor)) {
        player->interactRangeActor = NULL;
        player->heldActor = NULL;
        player->actor.child = NULL;
        player->stateFlags1 &= ~PLAYER_STATE1_CARRYING_ACTOR;
        return true;
    }

    return false;
}

s32 Player_InitOverrideInput(PlayState* play, PlayerOverrideInputEntry* inputEntry, u32 numPoints,
                             Vec3s* targetPosList) {
    inputEntry->numPoints = numPoints;
    inputEntry->curPoint = 0;
    inputEntry->targetPosList = targetPosList;
    return 1;
}

s32 func_801242B4(Player* player) {
    return (player->stateFlags1 & PLAYER_STATE1_8000000) && (player->currentBoots < PLAYER_BOOTS_ZORA_UNDERWATER);
}

void Player_UpdateBottleHeld(PlayState* play, Player* player, s32 item, s32 action) {
    Inventory_UpdateBottleItem(play, item, player->heldItemButton);

    if (item != ITEM_BOTTLE) {
        player->heldItemId = item;
        player->heldItemAction = action;
    }

    player->itemAction = action;
}

void func_80122F28(Player* player) {
    if ((player->actor.category == ACTORCAT_PLAYER) &&
        !(player->stateFlags1 & (PLAYER_STATE1_400 | PLAYER_STATE1_CARRYING_ACTOR | PLAYER_STATE1_200000 |
                                 PLAYER_STATE1_800000 | PLAYER_STATE1_20000000)) &&
        !(player->stateFlags2 & PLAYER_STATE2_1)) {
        if (player->doorType < PLAYER_DOORTYPE_NONE) {
            CutsceneManager_Queue(CS_ID_GLOBAL_TALK, 0);
        } else {
            CutsceneManager_Queue(CS_ID_GLOBAL_DOOR, 0);
        }
    }
}

static s32 Player_InBlockingCsMode(PlayState* play, Player* player) {
    return (player->stateFlags1 & (PLAYER_STATE1_DEAD | PLAYER_STATE1_200 | PLAYER_STATE1_20000000)) ||
           (player->csAction != PLAYER_CSACTION_NONE) || (play->transitionTrigger == TRANS_TRIGGER_START) ||
           (play->transitionMode != TRANS_MODE_OFF) || (player->stateFlags1 & PLAYER_STATE1_1) ||
           (player->stateFlags3 & PLAYER_STATE3_80) || play->isOverrideInputOn;
}

s32 Player_InCsMode(PlayState* play) {
    Player* player = GET_PLAYER(play);

    return Player_InBlockingCsMode(play, player) || (player->viewMode == PLAYER_VIEW_5);
}

s32 Player_GetEnvironmentalHazard(PlayState* play) {
    Player* player = GET_PLAYER(play);
    EnvHazardTextTriggerEntry* triggerEntry;
    s32 envHazard;

    if (play->roomEnvironmentType == ROOM_ENV_HOT) {
        envHazard = PLAYER_ENV_HAZARD_HOTROOM - 1;
    } else if ((player->transformation != PLAYER_FORM_ZORA) && (player->underwaterTimer > 80)) {
        envHazard = PLAYER_ENV_HAZARD_UNDERWATER_FREE - 1;
    } else if (player->stateFlags1 & PLAYER_STATE1_8000000) {
        if ((player->transformation == PLAYER_FORM_ZORA) && (player->currentBoots >= PLAYER_BOOTS_ZORA_UNDERWATER) &&
            (player->actor.bgCheckFlags & BGCHECKFLAG_GROUND)) {
            envHazard = PLAYER_ENV_HAZARD_UNDERWATER_FLOOR - 1;
        } else {
            envHazard = PLAYER_ENV_HAZARD_SWIMMING - 1;
        }
    } else {
        return PLAYER_ENV_HAZARD_NONE;
    }

    triggerEntry = &sEnvHazardTextTriggers[envHazard];
    if ((play == NULL || !(play->unk_0AAC & 1)) && !Player_InCsMode(play)) {
        if ((triggerEntry->flag) && !(gCommonData.envHazardTextTriggerFlags & triggerEntry->flag) &&
            (envHazard == (PLAYER_ENV_HAZARD_HOTROOM - 1))) {
            Message_StartTextbox(play, triggerEntry->textId, NULL);
            gCommonData.envHazardTextTriggerFlags |= triggerEntry->flag;
        }
    }

    return envHazard + 1;
}

void FUN_0020d8ec(Player* player, MtxF* mtx, Vec3f* dest) {
    if ((player->transformation == PLAYER_FORM_GORON) || (player->actor.id == ACTOR_EN_TEST3)) {
        Math_Vec3f_Copy(&player->unk_AF0[1], &player->meleeWeaponInfo[0].base);
        FUN_00224540(&dest[0], mtx, &D_00691FC8[0]);
        FUN_00224540(&dest[1], mtx, &D_00691FC8[1]);
        FUN_00224540(&dest[2], mtx, &D_00691FC8[2]);
        return;
    }

    if (player->currentMask == PLAYER_MASK_GIANT) {
        Math_Vec3f_Copy(&player->unk_AF0[1], &player->meleeWeaponInfo[0].base);
        FUN_00224540(&dest[0], mtx, &D_00691FEC[0]);
        FUN_00224540(&dest[1], mtx, &D_00691FEC[1]);
        FUN_00224540(&dest[2], mtx, &D_00691FEC[2]);
        return;
    }

    D_00691FA4[1].x = D_00691FA4[0].x;

    if (player->unk_ADD >= 3) {
        player->unk_ADD++;
        D_00691FA4[1].x *= 1.0f + ((9 - player->unk_ADD) * 0.1f);
    }

    D_00691FA4[1].x += 1200.0f;
    D_00691FA4[2].x = D_00691FA4[1].x;
    FUN_00224540(&dest[0], mtx, &D_00691FA4[0]);
    FUN_00224540(&dest[1], mtx, &D_00691FA4[1]);
    FUN_00224540(&dest[2], mtx, &D_00691FA4[2]);
}

#ifdef NON_MATCHING
// 5 words off, only D_801F59E0: the game reaches it as its unit's data base + 0x78 (0x6919BC), which needs all of that
// unit's data from C. MM3D's Player_SetModels; the shield helper and its two tests are inlined.
extern s32 D_801F59E0;
extern void** sPlayerDListGroups[];

static s32 Player_IsHoldingTwoHandedWeapon(Player* player) {
    // Relies on the itemActions for two-handed weapons being contiguous.
    if ((player->heldItemAction >= PLAYER_IA_SWORD_TWO_HANDED) && (player->heldItemAction <= PLAYER_IA_DEKU_STICK)) {
        return true;
    }

    return false;
}

static void Player_SetModelsForHoldingShield(Player* player) {
    if (player->stateFlags1 & PLAYER_STATE1_400000) {
        if ((player->itemAction < PLAYER_IA_NONE) || (player->itemAction == player->heldItemAction)) {
            if (!Player_IsHoldingTwoHandedWeapon(player)) {
                if (!Player_IsGoronOrDeku(player)) {
                    D_801F59E0 = player->transformation * 2;
                    player->rightHandType = PLAYER_MODELTYPE_RH_SHIELD;
                    player->rightHandDLists = &sPlayerDListGroups[PLAYER_MODELTYPE_RH_SHIELD][D_801F59E0];

                    if (player->sheathType == PLAYER_MODELTYPE_SHEATH_14) {
                        player->sheathType = PLAYER_MODELTYPE_SHEATH_12;
                    } else if (player->sheathType == PLAYER_MODELTYPE_SHEATH_15) {
                        player->sheathType = PLAYER_MODELTYPE_SHEATH_13;
                    }

                    player->sheathDLists = &sPlayerDListGroups[player->sheathType][D_801F59E0];
                    player->modelAnimType = PLAYER_ANIMTYPE_2;
                    player->itemAction = PLAYER_IA_MINUS1;
                }
            }
        }
    }
}

void FUN_0020a72c(Player* player, s32 modelGroup) {
    PlayerModelIndices* playerModelTypes;

    D_801F59E0 = player->transformation * 2;
    player->leftHandType = gPlayerModelTypes[modelGroup].leftHandType;
    player->rightHandType = gPlayerModelTypes[modelGroup].rightHandType;
    player->sheathType = gPlayerModelTypes[modelGroup].sheathType;

    if (player->sheathType == PLAYER_MODELTYPE_SHEATH_14) {
        if (BUTTON_ITEM_EQUIP(CUR_FORM, EQUIP_BUTTON_B) == ITEM_NONE) {
            player->sheathType = PLAYER_MODELTYPE_SHEATH_15;
        }
    }

    playerModelTypes = &gPlayerModelTypes[modelGroup];

    player->leftHandDLists = &sPlayerDListGroups[playerModelTypes->leftHandType][D_801F59E0];
    player->rightHandDLists = &sPlayerDListGroups[playerModelTypes->rightHandType][D_801F59E0];
    player->sheathDLists = &sPlayerDListGroups[playerModelTypes->sheathType][D_801F59E0];
    player->waistDLists = &sPlayerDListGroups[playerModelTypes->waistType][D_801F59E0];

    Player_SetModelsForHoldingShield(player);
}
#endif
}
