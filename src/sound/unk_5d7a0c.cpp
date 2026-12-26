/* RVCT 4.1 b1049 matched TU. */
/* FUN_005d7a0c (0x5D7A0C): pauses each of a track's channels, or lets them go on. Written from the game's code. */
#include "sound/voice.h"

extern "C" {

void FUN_005d7a0c(Unk63B520* track, bool flag) {
    for (Unk63B520Node* node = track->nodes; node != NULL; node = node->next) {
        node->SetPaused(flag);
    }
}
}
