/* armcc 5.04 b82 matched TU. */
/* FUN_0020ba34 (0x20BA34): true when a sword is on the B button and the player's unk_12051 is 4, in Fierce Deity form,
 * or in human form with a shield. Written from the game's code: no zeldaret counterpart. No assert string names the
 * file, so the name is a placeholder. */
#include "global.h"

extern "C" {

s32 FUN_0020ba34(Player* player) {
    if (((BUTTON_ITEM_EQUIP(CUR_FORM, EQUIP_BUTTON_B) == ITEM_SWORD_KOKIRI) ||
         (BUTTON_ITEM_EQUIP(CUR_FORM, EQUIP_BUTTON_B) == ITEM_SWORD_RAZOR) ||
         (BUTTON_ITEM_EQUIP(CUR_FORM, EQUIP_BUTTON_B) == ITEM_SWORD_GILDED) ||
         (BUTTON_ITEM_EQUIP(CUR_FORM, EQUIP_BUTTON_B) == ITEM_SWORD_DEITY)) &&
        (player->unk_12051 == 4)) {
        return true;
    }
    if (player->transformation == PLAYER_FORM_FIERCE_DEITY) {
        return true;
    }
    if ((player->currentShield != PLAYER_SHIELD_NONE) && (player->transformation == PLAYER_FORM_HUMAN)) {
        return true;
    }
    return false;
}
}
