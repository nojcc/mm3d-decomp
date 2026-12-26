/* RVCT 4.1 b1049 matched TU. */
/* The base class of the sound library's voices (Unk1B5D68 in include/sound/voice.h): its constructor (0x1B5D68), and
 * its slot 2 (0x5D8D3C), which the voices' own call out of line. Its slot 0 is not defined here, so this file does not
 * emit the vtable. Written from the game's code. */
#include "sound/voice.h"

Unk1B5D68::Unk1B5D68() : event(true), unk_0C(0), unk_0D(0), unk_0E(0), unk_0F(0), unk_10(0) {
    FUN_0017a900(&event);
}

void Unk1B5D68::vfunc_08() {
    unk_0C = 0;
    unk_0D = 0;
    unk_0E = 0;
    unk_0F = 0;
    unk_10 = 0;
    unk_14.Reset();
    unk_40 = 0;
}
