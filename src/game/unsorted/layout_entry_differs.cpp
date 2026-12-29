/* armcc 5.04 b82 matched TU. */
/* FUN_001273b4 (0x1273B4): 0 when its two arguments have the same bytes at +5 and +4 and the same word at +0, else 1
 * (LayoutDrawManager_DrawQueue calls it). Written from the game's code. */
#include "global.h"
#include "unk_6b35b0.h"

extern "C" {

bool FUN_001273b4(LayoutDrawIterator* a, LayoutDrawIterator* b) {
    if (a->index == b->index && a->order == b->order && a->list == b->list) {
        return false;
    }
    return true;
}
}
