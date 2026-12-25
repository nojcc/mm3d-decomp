/* RVCT 4.1 b1049 matched TU. */
/* FUN_0017b108 (0x17B108): stores the main halfword at +0x1A and marks it changed; returns whether the voices are up.
 * Written from the game's code. */
#include "global.h"
#include "unk_voices.h"

extern "C" {

bool FUN_0017b108(UnkVoices* self, s32 value) {
    if (!FUN_001c12b0()) {
        return false;
    }
    UnkVoiceMain* voice = self->main[self->mainIndex];
    voice->data.unk_16 = value;
    voice->flags |= 0x10000000;
    return true;
}
}
