/* armcc 5.04 b82 matched TU. */
/* FUN_0060a234 (0x60A234): frees the entries PlayState's pointer at +0x11008 holds. Written from the game's code. */
#include "global.h"
#include "unk_60a214.h"

extern "C" {

void FUN_0060a234(PlayState* play) {
    if (play->unk_11008 != NULL) {
        delete[] play->unk_11008;
        play->unk_11008 = NULL;
        play->unk_1100C = 0;
    }
}
}
