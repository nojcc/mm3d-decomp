/* armcc 5.04 b82 matched TU. */
/* The Bombers' Notebook's queue of events (ScheduleEventQueue): FUN_001cfcac (0x1CFCAC) returns it, built on first use,
 * FUN_001bb178 (0x1BB178) tells whether it is empty, and FUN_00112998 (0x112998) empties it. Written from the game's
 * code: no zeldaret counterpart. */
#include "global.h"

extern "C" {

ScheduleEventQueue* FUN_001cfcac(void) {
    static ScheduleEventQueue sScheduleEventQueue;

    return &sScheduleEventQueue;
}

s32 FUN_001bb178(ScheduleEventQueue* queue) {
    return queue->last < 0;
}

void FUN_00112998(ScheduleEventQueue* queue) {
    queue->last = -1;
}
}
