/* armcc 5.04 b82 matched TU. */
/* FUN_001b2b98 (0x1B2B98): whether the current entry of D_006890F4's table has none of the bits 2 of its flags.
 * FUN_001b2d44 (0x1B2D44): whether the current entry of D_006890F4's table has none of the bits 10 of its flags.
 * Written from the game's code. */
#include "global.h"

extern "C" {

s32 FUN_001b2b98(void) {
    UnkData_006890F4Table* table = D_006890F4.table;

    if (table != NULL && D_006890F4.index >= 0) {
        UnkData_006890F4Entry* entry = &table->entries[D_006890F4.index];

        if (entry != NULL && !(entry->flags & 2)) {
            return true;
        }
    }
    return false;
}

s32 FUN_001b2d44(void) {
    UnkData_006890F4Table* table = D_006890F4.table;

    if (table != NULL && D_006890F4.index >= 0) {
        UnkData_006890F4Entry* entry = &table->entries[D_006890F4.index];

        if (entry != NULL && !(entry->flags & 10)) {
            return true;
        }
    }
    return false;
}
}
