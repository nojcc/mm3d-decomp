/* armcc 5.04 b82 matched TU. */
/* FUN_001c6260 (0x1C6260): returns a step's links in the schedule data (include/z3Dschedule.h). Written from the game's
 * code; no assert string names the file. */
#include "global.h"

extern "C" {

ScheduleStepLinks* FUN_001c6260(ScheduleData* self, s32 step) {
    return &self->links[step];
}
}
