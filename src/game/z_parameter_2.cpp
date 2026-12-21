/* armcc 5.04 b82 matched TU. */
/* FUN_0022fbbc: Grezzo's, with no zeldaret counterpart; called twice from Item_Give and from 0x1B0330. With no Deku
 * Nuts, no Deku Sticks, no bomb bag and weekEventReg 12 bit 0x10 clear, it sets PlayState.unk_C4F4 to 0x26B. A unit
 * of its own, as z_parameter.cpp defines func_001F3D5C, which armcc could inline there. */
#include "global.h"

extern "C" void FUN_0022fbbc(PlayState* play) {
    if (func_001F3D5C(ITEM_DEKU_NUT) != ITEM_DEKU_NUT && func_001F3D5C(ITEM_DEKU_STICK) != ITEM_DEKU_STICK &&
        GET_CUR_UPG_VALUE(UPGRADE_BOMB_BAG) == 0 && !(WEEKEVENTREG(12) & 0x10)) {
        play->unk_C4F4 = 0x26B;
    }
}
