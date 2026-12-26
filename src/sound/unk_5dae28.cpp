/* RVCT 4.1 b1049 matched TU. */
/* One of a channel's modulations (Unk5DAE28 in include/sound/track.h). FUN_005dadfc (0x5DADFC) starts it;
 * FUN_005dae28 (0x5DAE28) sets its record up with FUN_001c2074, then the fields after it. Unk1C151C's constructor
 * (0x1C151C) does nothing; a channel's constructor hands its address to __aeabi_vec_ctor_nocookie_nodtor for the four
 * at its start. Written from the game's code.
 */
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

Unk5DAE28* FUN_005dae28(Unk5DAE28* self) {
    FUN_001c2074(self);
    self->unk_10 = 0;
    self->unk_14 = 0.0f;
    self->unk_18 = 1.0f;
    self->unk_1C = 0;
    self->unk_1D = 0;
    return self;
}
}
