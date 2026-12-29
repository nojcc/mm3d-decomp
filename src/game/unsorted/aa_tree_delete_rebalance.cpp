/* armcc 5.04 b82 matched TU. */
/* FUN_001c608c (0x1C608C): lowers a node's level when a child's is more than one below it, then does the skews and
 * splits that follow in an AA tree. The link is read again once the level is stored (0x1C60C8). Written from the game's
 * code. */
#include "global.h"
#include "unk_1c608c.h"

extern "C" {

void FUN_001c608c(Unk1C608C** link) {
    Unk1C608C* node = *link;

    if ((node->unk_0->unk_C < node->unk_C - 1) || (node->unk_4->unk_C < node->unk_C - 1)) {
        node->unk_C--;
        if ((*link)->unk_4->unk_C > node->unk_C) {
            (*link)->unk_4->unk_C = node->unk_C;
        }
        FUN_001cda58(link);
        FUN_001cda58(&(*link)->unk_4);
        FUN_001cda58(&(*link)->unk_4->unk_4);
        FUN_001cdaa4(link);
        FUN_001cdaa4(&(*link)->unk_4);
    }
}
}
