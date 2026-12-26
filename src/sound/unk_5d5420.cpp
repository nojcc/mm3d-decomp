/* RVCT 4.1 b1049 matched TU. */
/* FUN_005d5420 (0x5D5420): lets go of a bank, when there is one. Written from the game's code. */
#include "sound/voice.h"

extern "C" void FUN_005d5420(Unk5D5420* self) {
    if (self->active) {
        self->unk_0 = NULL;
        self->unk_4 = NULL;
        self->active = false;
    }
}
