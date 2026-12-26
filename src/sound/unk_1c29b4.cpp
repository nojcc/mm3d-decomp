/* RVCT 4.1 b1049 matched TU. */
/* Unk1B5CD8's FUN_001c29b4 (0x1C29B4): gives a voice what to play, and puts it in the sound thread's list of voices.
 * Written from the game's code. */
#include "sound/voice.h"

void Unk1B5CD8::FUN_001c29b4(const Unk1C29B4Info* info, const Unk1C29B4Range* range) {
    unk_6C.index = info->index;
    unk_6C.unit = info->unit;
    unk_6C.start = info->start;
    this->range = *range;
    unk_A0 = 1;
    FUN_001b4e08(FUN_001b5c30(), static_cast<Unk1D0F1C*>(this));
    unk_A2 = 1;
}
