/* armcc 5.04 b82 matched TU. */
/* FUN_003fbfb0 (0x3FBFB0): turns the second minigame timer off and returns 1. Written from the game's code. */
#include "global.h"

extern "C" {

s32 FUN_003fbfb0(void) {
    gCommonData.timerStates[TIMER_ID_MINIGAME_2] = TIMER_STATE_OFF;
    return true;
}
}
