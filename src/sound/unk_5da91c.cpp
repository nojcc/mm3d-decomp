/* RVCT 4.1 b1049 matched TU. */
/* FUN_005da91c (0x5DA91C): lets go of a channel's output, tells who took the channel, and gives the channel back to its
 * pool. Written from the game's code. */
#include "sound/voice.h"

extern "C" {

void FUN_005da91c(Unk63B520Node* node) {
    if (node->unk_1A8 != NULL) {
        FUN_001d0d28(node->unk_1A8);
        FUN_001d0cc0(node->unk_1A8);
        node->unk_1A8 = NULL;
        node->unk_134 = 0;
        node->unk_135 = 0;
        if (node->callback != NULL) {
            node->callback(node, 0, node->callbackArg);
        }
        if (node->unk_136 != 0) {
            node->unk_136 = 0;
            FUN_001c25fc(FUN_0017d650(), node);
        }
    }
}
}
