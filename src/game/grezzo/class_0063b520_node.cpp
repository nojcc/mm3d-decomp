/* armcc 5.04 b82 matched TU. */
/* FUN_001d6f20 (include/grezzo/class_0063b520.h): clears a list node's two words at +0x1A0 and +0x1A4, doing nothing
 * for a NULL node. Its own unit, as the destructor in src/game/grezzo/class_0063b520.cpp calls it out of line.
 * Written from the game's code; no assert string names the file. */
#include "grezzo/class_0063b520.h"

void FUN_001d6f20(Unk63B520Node* node) {
    if (node != NULL) {
        node->unk_1A0 = NULL;
        node->unk_1A4 = NULL;
    }
}
