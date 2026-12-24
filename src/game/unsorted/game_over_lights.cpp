/* armcc 5.04 b82 matched TU. */
/* FUN_0016f82c (0x16F82C): calls FUN_0018bb78 while the game over state is 2 to 19 or 21 to 23 (Play_Draw calls
 * it). Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_0016f82c(PlayState* play) {
    u16 state = play->gameOverState;

    if ((state >= 2 && state < 20) || (state >= 21 && state < 24)) {
        FUN_0018bb78(play);
    }
}
}
