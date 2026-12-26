/* RVCT 4.1 b1049 matched TU. */
/* FUN_001c2074 (0x1C2074): sets up its fields: 0, 6.25f, 0 and the bytes 1, 0 and 0. Written from the game's code. */
#include "sound/track.h"

extern "C" {

void FUN_001c2074(void* obj) {
    Unk1C2074* self = (Unk1C2074*)obj;

    self->unk_0 = 0.0f;
    self->unk_4 = 6.25f;
    self->unk_8 = 0;
    self->unk_C = 1;
    self->unk_D = 0;
    self->unk_E = 0;
}
}
