/* RVCT 4.1 b1049 matched TU. */
/* FUN_001d6f20 (include/sound/track.h): clears a list node's two words at +0x1A0 and +0x1A4, doing nothing
 * for a NULL node. Its own unit, as the destructor in src/sound/unk_63b520.cpp calls it out of line.
 * Written from the game's code; no assert string names the file. */
#include "sound/track.h"

void FUN_001d6f20(Unk63B520Node* node) {
    if (node != NULL) {
        node->callback = NULL;
        node->callbackArg = NULL;
    }
}
