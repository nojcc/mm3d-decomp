/* armcc 5.04 b82 matched TU. */
/* FUN_001c0f40 (0x1C0F40): an event of the Bombers' Notebook's data (include/z3Dschedule.h). Written from the game's
 * code.
 */
#include "global.h"

extern "C" {

ScheduleEvent* FUN_001c0f40(ScheduleData* self, s32 index) {
    return &self->events[index];
}
}
