/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Boss_01/z_boss_01.c.
 * Boss01_Stunned, in its own unit so the NON_MATCHING functions in z_boss_01.cpp stay as they are. `this` is `self`.
 * The speed steps by 1. */
#include "game/actors/Boss_01/z_boss_01.h"

#define TIMER_CURRENT_ACTION 0
#define ODOLWA_WAIT_RANDOM 100

extern "C" {

void Boss01_Stunned(Boss01* self, PlayState* play) {
    Math_ApproachZeroF(&self->actor.speed, 1.0f, 1.0f);
    if (self->timers[TIMER_CURRENT_ACTION] == 0) {
        Boss01_SetupWait(self, play, ODOLWA_WAIT_RANDOM);
    }
}
}
