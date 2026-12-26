/* RVCT 4.1 b1049 matched TU. */
/* FUN_005d88f4 (0x5D88F4): what a voice that plays one wave asks its channel to call when it lets go of it: the voice
 * forgets the channel, after stopping it for one of the reasons. Written from the game's code. */
#include "sound/voice.h"

extern "C" {

void FUN_005d88f4(Unk63B520Node* node, s32 reason, void* arg) {
    Unk1B5CD8* voice = (Unk1B5CD8*)arg;

    if (reason == 2) {
        FUN_001d6f20(node);
    }
    voice->channel = NULL;
}
}
