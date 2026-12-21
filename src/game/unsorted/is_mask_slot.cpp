/* FUN_005a129c (0x5A129C): whether an inventory slot is one of the 24 mask slots, which follow the 24 item slots
 * (SaveData.items and masks; callers 0x5C0390 and 0x5C0DC0). Written from the game's code: no zeldaret counterpart.
 */
#include "global.h"

extern "C" bool FUN_005a129c(s32 slot) {
    return (slot >= 24) && (slot < 48);
}
