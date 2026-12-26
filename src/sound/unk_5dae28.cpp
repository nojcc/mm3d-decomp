/* RVCT 4.1 b1049 matched TU. */
/* One of a channel's modulations (Unk5DAE28 in include/sound/track.h). FUN_005dadfc (0x5DADFC) starts it; its
 * constructor (0x5DAE28) is an array element's in the channel's, as are those of the record it starts with (0x5D508C,
 * from a track's) and of a block of samples (0x1C151C), which does nothing. Written from the game's code. */
#include "sound/track.h"

Unk1C151C::Unk1C151C() {
}

extern "C" {

void FUN_005dadfc(Unk5DAE28* self) {
    self->unk_14 = 0.0f;
    self->unk_18 = 1.0f;
    self->unk_10 = 0;
    self->unk_1C = 0;
    self->unk_1D = 0;
}
}

Unk1C2074::Unk1C2074() {
    FUN_001c2074(this);
}

Unk5DAE28::Unk5DAE28() : unk_10(0), unk_14(0.0f), unk_18(1.0f), unk_1C(0), unk_1D(0) {
}
