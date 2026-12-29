/* armcc 5.04 b82 NON_MATCHING. */
/* FUN_004fd700 (0x4FD700): whether the current entry of D_006890F4's table lets the map be shown, there is a player,
 * and the scene's map is owned or FUN_001cf004 says so. Its one caller is at 0x59B940. Written from the game's code. */
#include "global.h"

extern "C" {

#ifdef NON_MATCHING
// 2 words off: the game tests the entry only where it was set (0x4FD738). It matches with the entry set by one ?:
// expression, whose only reason is the generated code, so it is ruled out.
s32 FUN_004fd700(PlayState* play) {
    UnkData_006890F4Entry* entry = NULL;

    if (D_006890F4.table != NULL && D_006890F4.table->unk_04 != 0 && D_006890F4.index >= 0) {
        entry = &D_006890F4.table->entries[D_006890F4.index];
    }
    if (entry == NULL || (entry->flags & 2)) {
        return false;
    }
    if (GET_PLAYER(play) == NULL) {
        return false;
    }
    if (!Inventory_IsMapVisible(play->sceneNum) && !FUN_001cf004(play)) {
        return false;
    }
    return true;
}
#endif
}
