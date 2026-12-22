/* armcc 5.04 b82 matched TU. */
/* FUN_002631e8 (0x2631E8): what stops the purchase of an upgrade of the bomb bag: 5 with a big one already, 4 when the
 * rupees do not cover the price, 1 when nothing does. Written from the game's code. */
#include "global.h"

typedef struct UnkShopItem {
    /* 0x0 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x81B0];
    /* 0x83A8 */ s32 price;
} UnkShopItem;

extern "C" {

s32 FUN_002631e8(UnkShopItem* self) {
    if (GET_CUR_UPG_VALUE(1) > 1) {
        return 5;
    }
    if (gCommonData.save.rupees < self->price) {
        return 4;
    }
    return 1;
}
}
