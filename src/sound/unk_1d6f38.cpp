/* RVCT 4.1 b1049 matched TU. */
/* FUN_001d6f38 (0x1D6F38): stops the player, and FUN_001da174's object with it unless its byte at +0x138 is set.
 * Written from the game's code. */
#include "sound/track.h"

void Unk63B520Node::FUN_001d6f38() {
    if (unk_094.unk_00 != 4) {
        if (unk_1A8 != NULL) {
            if (unk_138 == 0) {
                FUN_001da174(unk_1A8, 1);
            }
        }
        unk_094.unk_00 = 4;
    }
    unk_134 = 0;
}
