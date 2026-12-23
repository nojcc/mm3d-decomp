/* armcc 5.04 b82 matched TU. */
/* FUN_003e6adc (0x3E6ADC): plays the actor's cutscene and sets the week event of its parameters, or queues the
 * cutscene. Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_003e6adc(Actor* actor, PlayState* play) {
    if (CutsceneManager_IsNext(actor->csId, 0)) {
        CutsceneManager_StartWithPlayerCs(actor->csId, actor);
        SET_WEEKEVENTREG((u16)actor->params);
    } else {
        CutsceneManager_Queue(actor->csId, 1);
    }
}
}
