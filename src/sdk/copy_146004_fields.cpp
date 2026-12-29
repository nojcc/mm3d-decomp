/* RVCT 4.1 b1049 matched TU. */
/* FUN_001cdc6c (0x1CDC6C): under the lock, copies four fields of the object out when its byte at +0x51 is set, and
 * returns whether it is. No assert string names the file, so the name is a placeholder. Written from the game's code.
 */
#include "unk_146004.h"

extern "C" {

bool FUN_001cdc6c(Unk63B5F4* self, Unk1CDC6C* out) {
    Unk146004Lock lock;

    if (!self->unk_51) {
        return false;
    }
    out->unk_0 = self->unk_88;
    out->unk_4 = self->unk_84;
    out->unk_8 = self->unk_8C;
    out->unk_C = self->unk_98;
    return true;
}
}
