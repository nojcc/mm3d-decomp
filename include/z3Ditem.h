// Items, inventory slots, upgrades and item icons (docs/items.md).
#ifndef MM3D_Z3DITEM_H
#define MM3D_Z3DITEM_H

#include "types.h"

// Item buttons, in this order in both arrays (docs/items.md).
#define EQUIP_BUTTON_B 0
#define EQUIP_BUTTON_Y 1
#define EQUIP_BUTTON_X 2
#define EQUIP_BUTTON_I 3
#define EQUIP_BUTTON_II 4
#define ITEM_OCARINA 0x00
#define ITEM_BOW 0x01
#define ITEM_ARROW_FIRE 0x02
#define ITEM_ARROW_ICE 0x03
#define ITEM_ARROW_LIGHT 0x04
#define ITEM_BOMB 0x06
#define ITEM_BOMBCHU 0x07
#define ITEM_DEKU_STICK 0x08
#define ITEM_DEKU_NUT 0x09
#define ITEM_MAGIC_BEANS 0x0A
#define ITEM_POWDER_KEG 0x0C
#define ITEM_PICTOGRAPH_BOX 0x0D
#define ITEM_BOTTLE 0x12 // empty
// The transformation masks, the masks' first four: Deku, Goron, Zora, Fierce Deity.
#define ITEM_MASK_DEKU 0x32
#define ITEM_MASK_FIERCE_DEITY 0x35
#define ITEM_MASK_BUNNY 0x39
#define ITEM_NONE 0xFF
#define SLOT_OCARINA 0 // SaveData.items
#define SLOT_BOW 1
#define SLOT_BOMB 6
#define SLOT_PICTOGRAPH_BOX 13
#define MASK_SLOTS_FIRST 24
#define SLOT_MASK_BUNNY 32
#define BOTTLE_SLOTS_FIRST 48
#define INVENTORY_SLOTS 55 // items, masks, then seven bottles (docs/items.md)

// SaveData.upgrades: the wallet, 0 holds 99 rupees and 1 holds 200.
#define UPGRADE_WALLET_SHIFT 12
#define UPGRADE_WALLET_MASK 0x3000
// SaveData.upgrades' fields, the index into gUpgradeMasks, gUpgradeShifts and gUpgradeCapacities.
#define UPGRADE_QUIVER 0
#define UPGRADE_BOMB_BAG 1
#define UPGRADE_WALLET 4
#define UPGRADE_STICKS 6
#define UPGRADE_NUTS 7
#define UPGRADE_COUNT 8

#define UPGRADE_LEVELS 4

// sItemIconFrames: no icon.
#define ITEM_ICON_NONE 0xFF
#define ITEM_ICON_COUNT 0xA0

extern uint8_t sItemIconFrames[ITEM_ICON_COUNT];                   // 0x006562F0
extern uint8_t gUpgradeShifts[UPGRADE_COUNT];                      // 0x00626C54
extern uint8_t gItemSlots[];                                       // 0x00626CFC
extern uint32_t gUpgradeMasks[UPGRADE_COUNT];                      // 0x00626D5C
extern uint16_t gUpgradeCapacities[UPGRADE_COUNT][UPGRADE_LEVELS]; // 0x00626D80

#endif
