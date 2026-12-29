/* armcc 5.04 b82 matched TU. */
/* FUN_002105d4 (0x2105D4): MM3D's own: stores an inventory slot's item where mm assigns it. FUN_0023bd80
 * (0x23BD80): as mm's Inventory_ChangeUpgrade (zeldaret/mm, CC0-1.0, src/code/z_inventory.c). Written from the
 * game's code.
 * Inventory_UpdateBottleItem (0x233288): from mm's src/code/z_parameter.c. In MM3D a negative button is a slot
 * (0x23329C) and changes no button; it loads no icon and leaves the pause menu's item; the hot spring water's timer is
 * 70 (mm's 60), and item 0x26 starts one of 120 (0x2332FC). */
#include "global.h"

extern "C" {

void FUN_002105d4(s16 slot, u8 item) {
    u8* items = gCommonData.save.items;

    items[slot] = item;
}

void Inventory_UpdateBottleItem(PlayState* play, u8 item, s8 btn) {
    s8 slot = (btn < 0) ? -btn : GET_CUR_FORM_BTN_SLOT(btn);

    FUN_002105d4(slot, item);

    if (btn >= 0) {
        SET_CUR_FORM_BTN_ITEM(btn, item);
        gCommonData.buttonStatus[btn] = BUTTON_ENABLED;
    }

    if (item == ITEM_HOT_SPRING_WATER) {
        FUN_0023af40(70, slot - BOTTLE_SLOTS_FIRST);
    } else if (item == ITEM_HYLIAN_LOACH) {
        FUN_0023af40(120, slot - BOTTLE_SLOTS_FIRST);
    }
}

void FUN_0023bd80(s32 upgrade, u32 value) {
    u32 upgrades = gCommonData.save.upgrades;

    upgrades &= gUpgradeNegMasks[upgrade];
    upgrades |= value << gUpgradeShifts[upgrade];
    gCommonData.save.upgrades = upgrades;
}
}
