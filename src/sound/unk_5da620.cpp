/* RVCT 4.1 b1049 matched TU. */
/* FUN_005da620 (0x5DA620): takes a channel from its pool and gives it an output for so many sides at a priority.
 * Without an output the channel goes back. Written from the game's code. */
#include "global.h"
#include "sound/track.h"

extern "C" {

Unk63B520Node* FUN_005da620(s32 count, s32 priority, Unk63B520NodeCallback callback, void* arg) {
    Unk63B520Node* node = FUN_005d8238(FUN_0017d650());

    if (node == NULL) {
        return NULL;
    }
    node->unk_136 = 1;

    Unk5D60F8* output = FUN_001cc958(FUN_001cca4c(), count, priority, FUN_001c2574, node);

    if (output == NULL) {
        FUN_001c25fc(FUN_0017d650(), node);
        return NULL;
    }
    node->unk_1A8 = output;
    FUN_005dabec(node, callback, arg);
    return node;
}
}
