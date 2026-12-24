/* armcc 5.04 b82 matched TU. */
/* FUN_002105d4 (0x2105D4): MM3D's own: stores an inventory slot's item where mm assigns it. FUN_0023bd80
 * (0x23BD80): as mm's Inventory_ChangeUpgrade (zeldaret/mm, CC0-1.0, src/code/z_inventory.c). Written from the
 * game's code. */
#include "global.h"

extern "C" {

void FUN_002105d4(s16 slot, u8 item) {
    u8* items = gCommonData.save.items;

    items[slot] = item;
}

void FUN_0023bd80(s32 upgrade, u32 value) {
    u32 upgrades = gCommonData.save.upgrades;

    upgrades &= gUpgradeNegMasks[upgrade];
    upgrades |= value << gUpgradeShifts[upgrade];
    gCommonData.save.upgrades = upgrades;
}
}
