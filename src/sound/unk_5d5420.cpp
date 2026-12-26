/* RVCT 4.1 b1049 matched TU. */
/* What a sequence's voice keeps of a bank and of its waves (include/sound/voice.h): the constructors of the two array
 * elements (0x1C20A4 and 0x1C20B8), FUN_005d5420 (0x5D5420), which lets go of a bank when there is one, and
 * FUN_005d5e84 (0x5D5E84), which does so for the waves. Written from the game's code. */
#include "sound/voice.h"

Unk5D5420::Unk5D5420() : unk_0(NULL), unk_4(NULL), active(0) {
}

Unk5D5E84::Unk5D5E84() : unk_0(0), unk_4(0), unk_8(0), unk_C(0) {
}

extern "C" {

void FUN_005d5e84(Unk5D5E84* self) {
    if (self->unk_C) {
        self->unk_0 = 0;
        self->unk_4 = 0;
        self->unk_8 = 0;
        self->unk_C = false;
    }
}
}

extern "C" void FUN_005d5420(Unk5D5420* self) {
    if (self->active) {
        self->unk_0 = NULL;
        self->unk_4 = NULL;
        self->active = false;
    }
}
