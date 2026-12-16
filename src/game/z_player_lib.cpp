/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_player_lib.c. Function bodies unchanged but for
 * MM3D's in func_80122F28: `doorType < PLAYER_DOORTYPE_NONE` for mm's `<= PLAYER_DOORTYPE_TALKING`, and the second
 * argument to CutsceneManager_Queue (0). */
#include "global.h"

extern "C" {

s32 Player_GetMask(PlayState* play) {
    Player* player = GET_PLAYER(play);

    return player->currentMask;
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
}
