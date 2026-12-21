/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_inventory.c, with MM3D's own inventory accessors
 * (Inventory_GetSlotItem, FUN_0023d784, FUN_002105d4, Inventory_SetAmmo, Inventory_GetAmmo and FUN_001dae18), which the
 * game calls out of line. MM3D differences: Inventory_DeleteEquipment tests and clears the shield with the mask 0xF0 as
 * a constant. Inventory_GetBtnBItem: Grezzo adds a case: with SaveData.unk_0000 at 20, B's do action 38 gives 77 and
 * any other gives ITEM_NONE. */
#include "global.h"

extern "C" {

u8 Inventory_GetSlotItem(s32 slot) {
    return gCommonData.save.items[slot];
}

u8 FUN_0023d784(s32 slot) {
    return gCommonData.save.masks[slot];
}

#ifdef NON_MATCHING
// Both: the game stores through one literal for the items' address (strb [r2, r0], and the ammo at +0x3C from it);
// armcc adds the index to gCommonData's address and stores at +0x17C (or uses the ammo's address).
void FUN_002105d4(s16 slot, u8 item) {
    gCommonData.save.items[slot] = item;
}

void Inventory_SetAmmo(u8 item, s8 count) {
    gCommonData.save.ammo[gItemSlots[item]] = count;
}
#endif

u8 Inventory_GetAmmo(u8 item) {
    return gCommonData.save.ammo[gItemSlots[item]];
}

u8 FUN_001dae18(u8 slot) {
    return D_006273AC[slot];
}

u8 Inventory_DeleteEquipment(PlayState* play, s16 equipment) {
    Player* player = GET_PLAYER(play);

    if (gCommonData.save.equipment.swordShield & 0xF0) {
        gCommonData.save.equipment.swordShield &= ~0xF0;
        Player_SetEquipmentData(play, player);
        return true;
    }
    return false;
}

#ifdef NON_MATCHING
// The game sets index to 0 last, after the compares, and subtracts index << 5 as an rsb and an add.
s32 Inventory_IsMapVisible(s16 sceneId) {
    s16 index = 0;

    if (sceneId >= 0x20) {
        if (sceneId < 0x40) {
            index = 1;
        } else if (sceneId < 0x60) {
            index = 2;
        } else if (sceneId < 0x80) {
            index = 3;
        } else if (sceneId < 0xA0) {
            index = 4;
        } else if (sceneId < 0xC0) {
            index = 5;
        } else if (sceneId < 0xE0) {
            index = 6;
        }
    }

    if (gCommonData.save.scenesVisible[index] & gBitFlags[sceneId - (index << 5)]) {
        return true;
    }
    return false;
}
#endif

s16 Inventory_GetSkullTokenCount(s16 sceneIndex) {
    if (sceneIndex == SCENE_KINSTA1) {
        return (gCommonData.save.skullTokenCount & 0xFFFF0000) >> 0x10;
    } else {
        return gCommonData.save.skullTokenCount & 0xFFFF;
    }
}

s32 Inventory_GetBtnBItem(PlayState* play) {
    if (gCommonData.buttonStatus[EQUIP_BUTTON_B] == BUTTON_DISABLED) {
        return ITEM_NONE;
    } else if (gCommonData.save.bButtonStatus == BUTTON_DISABLED) {
        return ITEM_NONE;
    } else if (BUTTON_ITEM_EQUIP(CUR_FORM, EQUIP_BUTTON_B) == ITEM_NONE) {
        if (play->bButtonPlayerDoActionActive && (play->bButtonPlayerDoAction != 0)) {
            if (gCommonData.save.unk_0000 != 20) {
                return play->bButtonPlayerDoAction;
            }
            if (play->bButtonPlayerDoAction == 38) {
                return 77;
            }
        }
        return ITEM_NONE;
    } else {
        return BUTTON_ITEM_EQUIP(CUR_FORM, EQUIP_BUTTON_B);
    }
}
}
