/* armcc 5.04 b82 matched TU. */
/* FUN_0017b108 (0x17B108): stores the main halfword at +0x1A and marks it changed; returns whether the voices are up.
 * Written from the game's code. */
#include "global.h"
#include "unk_voices.h"

struct UnkVoicesMain : UnkVoices {
    s32 Set1A(u16 value) {
        if (!FUN_001c12b0()) {
            return false;
        }
        UnkVoiceMain* voice = main[mainIndex];
        voice->unk_1A = value;
        voice->flags |= 0x10000000;
        return true;
    }
};

extern "C" {

bool FUN_0017b108(UnkVoices* self, u16 value) {
    return ((UnkVoicesMain*)self)->Set1A(value);
}
}
