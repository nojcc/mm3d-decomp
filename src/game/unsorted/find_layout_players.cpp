/* armcc 5.04 b82 matched TU. */
/* FUN_005fd7c0 (0x5FD7C0): finds a layout's animation players by their names. Written from the game's code; no assert
 * string names the file. */
#include "global.h"

extern "C" {

void FUN_005fd7c0(UiLayout* layout, const char** names, UiAnimPlayer** players, s32 count) {
    s32 i;

    for (i = 0; i < count; i++) {
        players[i] = UiLayout_FindPlayer(layout, names[i]);
    }
}
}
