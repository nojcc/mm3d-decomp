/* armcc 5.04 b82 matched TU. */
/* FUN_0022f5bc (0x22F5BC): finds the item and the arrow the player shoots, and how many are left. Written from the
 * game's code.
 * func_80831194 (0x1EEE94), from zeldaret/mm's z_player.c (https://github.com/zeldaret/mm, CC0-1.0, commit
 * c632c7afa7c1501e44cff42e5f45f8ef14d40b69), lets an arrow, a nut or the hookshot go. MM3D has no rumble, -14 for mm's
 * -10 (0x1EEFF8) and unk_D57 at 30 frames a second (0x1EEED8 to 0x1EEF04), and clears heldActor before actor.child
 * (0x1EEF10, 0x1EEF14). FUN_0021b868 is Player_IsHoldingHookshot, and FUN_0022f5bc func_808305BC. */
#include "global.h"

extern "C" {

s32 FUN_0022f5bc(PlayState* play, Player* player, s32* itemId, s32* typeParam) {
    if (player->heldItemAction == 18) {
        *itemId = 9;
        *typeParam = (player->transformation == PLAYER_FORM_DEKU) ? 7 : 6;
    } else {
        *itemId = 1;
        if (player->stateFlags1 & 0x800000) {
            *typeParam = 1;
        } else {
            *typeParam = player->heldItemAction - 7;
        }
    }
    if (player->transformation == PLAYER_FORM_DEKU) {
        return (gCommonData.save.magic >= 2 || (CHECK_WEEKEVENTREG(WEEKEVENTREG_08_01) && play->sceneNum == 17)) ? 1
                                                                                                                 : 0;
    }
    if (player->stateFlags3 & 0x400) {
        return 1;
    }
    if (gCommonData.minigameStatus == 1) {
        return play->interfaceCtx.minigameAmmo;
    }
    if (play->bButtonAmmoPlusOne != 0) {
        return play->bButtonAmmoPlusOne;
    }
    return Inventory_GetAmmo(*itemId);
}

bool func_80831194(PlayState* play, Player* player) {
    if (player->heldActor != NULL) {
        if (!FUN_0021b868(player)) {
            s32 item;
            s32 arrowType;

            FUN_0022f5bc(play, player, &item, &arrowType);
            if ((player->transformation != PLAYER_FORM_DEKU) && !(player->stateFlags3 & PLAYER_STATE3_400)) {
                if (gCommonData.minigameStatus == 1) {
                    if ((play->sceneNum != SCENE_SYATEKI_MIZU) && (play->sceneNum != SCENE_F01) &&
                        (play->sceneNum != SCENE_SYATEKI_MORI)) {
                        play->interfaceCtx.minigameAmmo--;
                    }
                } else if (play->bButtonAmmoPlusOne != 0) {
                    play->bButtonAmmoPlusOne--;
                } else {
                    Inventory_ChangeAmmo(item, -1);
                }
            }

            if (play->bButtonAmmoPlusOne == 1) {
                play->bButtonAmmoPlusOne = -14;
            }
        } else {
            player->unk_B48 = 0.0f;
        }

        player->unk_D57 = (s32)(((player->transformation == PLAYER_FORM_DEKU) ? 20 : 4) * 3.0f / 2.0f + 0.5f);

        player->heldActor->parent = NULL;
        player->heldActor = NULL;
        player->actor.child = NULL;
        return true;
    }

    return false;
}
}
