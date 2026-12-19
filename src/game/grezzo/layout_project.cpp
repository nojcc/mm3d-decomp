/* armcc 5.04 b82 matched TU. */
/* LayoutProject (include/z3Dlayout.h), the layout project rom:/layout/Joker.mfpj. No zeldaret counterpart.
 * FUN_001988e8 tells whether an entry is loaded (its state 2). FUN_001512d4 and FUN_00161b6c hand an entry to the
 * functions that do the work; FUN_00161b6c's tail branch to FUN_00161b7c, the next function, is a NOP (armlink's
 * --branchnop). */
#include "global.h"
#include <string.h>

u16 LayoutProject::FindId(const char* name) {
    u16 i;

    for (i = 0; i < numNames; i++) {
        if (strcmp(names[i].name, name) == 0) {
            return i;
        }
    }
    return LAYOUT_ID_NONE;
}

int LayoutProject::FUN_001988e8(u16 id) {
    return entries[id].state == 2;
}

int LayoutProject::FUN_001512d4(u16 id, s32 arg) {
    if (id < numEntries) {
        return FUN_0012cebc(&entries[id], arg);
    }
    return 0;
}

void LayoutProject::FUN_00161b6c(u16 id) {
    FUN_00161b7c(&entries[id]);
}
