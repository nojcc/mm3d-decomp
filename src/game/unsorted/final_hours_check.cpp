/* armcc 5.04 b82 matched TU. */
/* A Grezzo function with no mm counterpart and no assert string to name its file: whether the final hours have
 * come. True after the third day, in the third night (from midnight to 6:00, at midnight itself only without the
 * ocarina), or at midnight in the Clock Tower; the test mm's EnTest4 makes for the festival cutscene. */
#include "global.h"

extern "C" {

s32 FUN_0036cb04(PlayState* play) {
    if ((CURRENT_DAY > 3) ||
        ((CURRENT_DAY == 3) && (CURRENT_TIME < CLOCK_TIME(6, 0)) &&
         ((CURRENT_TIME != CLOCK_TIME(0, 0)) || (Inventory_GetSlotItem(SLOT_OCARINA) == ITEM_NONE))) ||
        ((CURRENT_DAY == 3) && (CURRENT_TIME == CLOCK_TIME(0, 0)) && (play->sceneNum == SCENE_CLOCKTOWER))) {
        return true;
    }
    return false;
}
}
