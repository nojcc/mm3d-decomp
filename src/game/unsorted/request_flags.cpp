/* armcc 5.04 b82 matched TU. */
/* FUN_001c1184 starts a player again when it has an animation; called from 0x191ED8,
 * 0x59AE2C, 0x5AEE9C and 0x5F6B70. Written from the game's code; no assert string names the file. */
#include "global.h"

extern "C" void FUN_001c1184(UiAnimPlayer* self) {
    if (self->anim != NULL) {
        self->playing = true;
    }
    self->unk_0A = true;
}
