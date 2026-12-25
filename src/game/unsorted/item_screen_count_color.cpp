/* armcc 5.04 b82 matched TU. */
/* ItemScreen_CountColor (0x5A1738): colours an item icon's count by the item's ammo: empty, full, or neither
 * (docs/ui.md "Item icons"). Written from the game's code; no assert string names the file. */
#include "global.h"
#include "z3Ditem.h"
#include "z3Dlayout.h"

#define MAGIC_BEANS_MAX 20
#define POWDER_KEG_MAX 1

extern "C" {

void ItemScreen_CountColor(ItemIcon* self, u8 item) {
    s32 max;
    s32 ammo;
    s32 color;

    switch (item) {
        case ITEM_BOW:
        case ITEM_ARROW_FIRE:
        case ITEM_ARROW_ICE:
        case ITEM_ARROW_LIGHT:
            max = CUR_CAPACITY(UPGRADE_QUIVER);
            break;
        case ITEM_BOMB:
        case ITEM_BOMBCHU:
            max = CUR_CAPACITY(UPGRADE_BOMB_BAG);
            break;
        case ITEM_DEKU_STICK:
            max = CUR_CAPACITY(UPGRADE_STICKS);
            break;
        case ITEM_DEKU_NUT:
            max = CUR_CAPACITY(UPGRADE_NUTS);
            break;
        case ITEM_MAGIC_BEANS:
            max = MAGIC_BEANS_MAX;
            break;
        case ITEM_POWDER_KEG:
            max = POWDER_KEG_MAX;
            break;
        default:
            ItemIcon_SetCountColor(self, ITEM_ICON_COUNT_NORMAL);
            return;
    }
    ammo = Inventory_GetAmmo(item);
    if (ammo <= 0) {
        color = ITEM_ICON_COUNT_EMPTY;
    } else if (max <= ammo) {
        color = ITEM_ICON_COUNT_FULL;
    } else {
        color = ITEM_ICON_COUNT_NORMAL;
    }
    ItemIcon_SetCountColor(self, color);
}
}
