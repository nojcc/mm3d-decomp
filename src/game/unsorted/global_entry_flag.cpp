/* armcc 5.04 b82 matched TU. */
/* FUN_00177940 (0x177940): whether bit 2 is set in the current entry of D_006890F4's table. Written from the game's
 * code: no zeldaret counterpart. No assert string names the file, so the name is a placeholder. */
#include "global.h"

extern "C" {

bool FUN_00177940(PlayState* play) {
    if (D_006890F4.table != NULL && D_006890F4.index >= 0) {
        UnkData_006890F4Entry* entry = &D_006890F4.table->entries[D_006890F4.index];

        if (entry != NULL && (entry->flags & 4)) {
            return true;
        }
    }
    return false;
}
}
