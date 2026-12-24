/* armcc 5.04 b82 matched TU. */
/* FUN_003d2e18 (0x3D2E18): stops the second minigame timer unless its state is 6. FUN_004889b0 (0x4889B0): stops it
 * when the actor's params are not 0x1FF and the timer is on. Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_003d2e18(void) {
    if (gCommonData.timerStates[TIMER_ID_MINIGAME_2] != TIMER_STATE_6) {
        gCommonData.timerStates[TIMER_ID_MINIGAME_2] = TIMER_STATE_STOP;
    }
}

void FUN_004889b0(Actor* self) {
    if (self->params != 0x1FF && gCommonData.timerStates[TIMER_ID_MINIGAME_2] > TIMER_STATE_OFF) {
        gCommonData.timerStates[TIMER_ID_MINIGAME_2] = TIMER_STATE_STOP;
    }
}
}
