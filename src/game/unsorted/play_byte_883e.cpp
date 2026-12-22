/* armcc 5.04 b82 matched TU. */
/* FUN_004da8f4 (0x4DA8F4): clears the play state's byte at +0x883E and calls FUN_001736ac when it is set. Written from
 * the game's code. */
#include "global.h"

extern "C" {

void FUN_001736ac(PlayState* play); // 0x1736AC

void FUN_004da8f4(void* self, PlayState* play) {
    if (play->unk_883E) {
        play->unk_883E = 0;
        FUN_001736ac(play);
    }
}
}
