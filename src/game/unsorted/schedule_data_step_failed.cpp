/* armcc 5.04 b82 NON_MATCHING. */
/* ScheduleData_StepFailed (0x1C0CC8): marks a step of the notebook's schedule failed, with its events and people.
 * Written from the game's code; mm keeps no such table. The
 * game works out the person's index twice to set the last bit (0x1C0E50 to 0x1C0E84). */
#include "global.h"
#include "z3Dschedule.h"

extern "C" {

#ifdef NON_MATCHING
// About 75 words off.
static u8 ScheduleStepLinks_Person(ScheduleStepLinks* links, s32 i) {
    return links->people[i] != 0 ? links->people[i] - 1 : 0xFF;
}

void ScheduleData_StepFailed(ScheduleData* self, s32 step) {
    s32 i;

    if (gCommonData.save.scheduleSteps[step] & SCHEDULE_STEP_OUTCOME) {
        return;
    }
    gCommonData.save.scheduleSteps[step] =
        (gCommonData.save.scheduleSteps[step] & ~SCHEDULE_STEP_HEARD) | SCHEDULE_STEP_FAILED;

    for (i = 0; i < 4; i++) {
        u8 event;

        if (self->links[step].events[i] == 0) {
            break;
        }
        event = self->links[step].events[i] - 1;
        if (!(gCommonData.save.scheduleEvents[event].flags & SCHEDULE_EVENT_STARTED)) {
            gCommonData.save.scheduleEvents[event].flags |= 1;
        } else {
            gCommonData.save.scheduleEvents[event].flags = (gCommonData.save.scheduleEvents[event].flags & ~0xC) | 4;
        }
        gCommonData.save.scheduleEvents[event].flags &= ~SCHEDULE_EVENT_HEARD;
    }

    for (i = 0; i < 4; i++) {
        ScheduleStepLinks* links = &self->links[step];
        u16* personFlags;

        if (ScheduleStepLinks_Person(links, i) == 0xFF) {
            break;
        }
        personFlags = &gCommonData.save.schedulePeople[ScheduleStepLinks_Person(links, i)];
        if ((*personFlags & SCHEDULE_PERSON_LISTED) < 2 && !(*personFlags & SCHEDULE_PERSON_LISTED_TOO)) {
            gCommonData.save.schedulePeople[ScheduleStepLinks_Person(links, i)] =
                gCommonData.save.schedulePeople[ScheduleStepLinks_Person(links, i)] | 2;
        }
    }
}
#endif
}
