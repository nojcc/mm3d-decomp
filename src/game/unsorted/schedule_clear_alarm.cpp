/* armcc 5.04 b82 matched TU. */
/* ScheduleData_ClearAlarm (0x5B506C): clears the notebook's alarm in the save (docs/ui.md). Written from the game's
 * code. */
#include "global.h"

extern "C" {

void ScheduleData_ClearAlarm(ScheduleData* self) {
    gCommonData.save.scheduleAlarm.person = 0xFF;
    gCommonData.save.scheduleAlarm.day = 0;
    gCommonData.save.scheduleAlarm.time = 0;
}
}
