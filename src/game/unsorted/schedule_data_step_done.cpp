/* armcc 5.04 b82 NON_MATCHING. */
/* ScheduleData_StepDone (0x1CA7BC): marks a step of the notebook's schedule done, with its events and people, and the
 * steps heard of through it. Written from the game's code; mm keeps no such table. ScheduleData_StepHeard (0x1C0EA0) is
 * inlined. The game tests the person's index again to set the last bit (0x1CAA0C). */
#include "global.h"
#include "z3Dschedule.h"

extern "C" {

#ifdef NON_MATCHING
// About 156 words off.
static u8 ScheduleStepLinks_Person(ScheduleStepLinks* links, s32 i) {
    return links->people[i] != 0 ? links->people[i] - 1 : 0xFF;
}

void ScheduleData_StepHeard(ScheduleData* self, s32 step) {
    s32 i;

    if (!(gCommonData.save.scheduleSteps[step] & SCHEDULE_STEP_KNOWN) &&
        !(gCommonData.save.scheduleSteps[step] & SCHEDULE_STEP_HEARD) &&
        ((gCommonData.save.scheduleSteps[step] & SCHEDULE_STEP_OUTCOME) != SCHEDULE_STEP_FAILED)) {
        gCommonData.save.scheduleSteps[step] |= SCHEDULE_STEP_HEARD;

        for (i = 0; i < 4; i++) {
            u8 event;

            if (self->links[step].events[i] == 0) {
                break;
            }
            event = self->links[step].events[i] - 1;
            if (!(gCommonData.save.scheduleEvents[event].flags & SCHEDULE_EVENT_STARTED) &&
                !(gCommonData.save.scheduleEvents[event].flags & SCHEDULE_EVENT_HEARD)) {
                gCommonData.save.scheduleEvents[event].flags |= SCHEDULE_EVENT_HEARD;
            }
        }
    }
}

void ScheduleData_StepDone(ScheduleData* self, s32 step) {
    s32 i;
    s32 j;
    s32 k;

    if (!(gCommonData.save.scheduleSteps[step] & SCHEDULE_STEP_KNOWN)) {
        ScheduleData_StepKnown(self, step);
    }
    gCommonData.save.scheduleSteps[step] =
        (gCommonData.save.scheduleSteps[step] & ~SCHEDULE_STEP_FAILED) | SCHEDULE_STEP_DONE;

    for (i = 0; i < 4; i++) {
        u8 event;
        ScheduleEvent* entry;
        ScheduleEventState* state;
        bool done;

        if (self->links[step].events[i] == 0) {
            break;
        }
        event = self->links[step].events[i] - 1;
        entry = &self->events[event];
        state = &gCommonData.save.scheduleEvents[event];

        for (j = 0; j < entry->stepCount; j++) {
            if (entry->steps[j] == step) {
                if (state->unk_00 < j) {
                    state->unk_00 = j;
                }
                break;
            }
        }

        if (entry->flags & SCHEDULE_EVENT_DONE_LAST) {
            done = j == entry->stepCount - 1;
        } else {
            done = true;
            for (k = 0; k < entry->stepCount; k++) {
                if ((gCommonData.save.scheduleSteps[entry->steps[k]] & SCHEDULE_STEP_OUTCOME) != SCHEDULE_STEP_DONE) {
                    done = false;
                    break;
                }
            }
        }

        if (done) {
            state->flags |= SCHEDULE_EVENT_DONE;
        } else {
            state->flags |= 0x40;
        }

        for (k = 0; k < self->events[event].stepCount; k++) {
            if (state->unk_04[k] == 0) {
                state->unk_04[k] = j + 1;
                break;
            }
            if (state->unk_04[k] == j + 1) {
                break;
            }
        }

        state->flags &= ~SCHEDULE_EVENT_HEARD;
    }

    for (i = 0; i < 4; i++) {
        u8 person = ScheduleStepLinks_Person(&self->links[step], i);
        bool done;

        if (person == 0xFF) {
            break;
        }
        if (gCommonData.save.schedulePeople[person] & 0x10) {
            continue;
        }

        done = true;
        for (k = 0; k < 8; k++) {
            u8 other = self->people[person].steps[k].step;

            if (other == 0xFF) {
                break;
            }
            if ((self->people[person].steps[k].part == 1) &&
                ((gCommonData.save.scheduleSteps[other] & SCHEDULE_STEP_OUTCOME) != SCHEDULE_STEP_DONE) &&
                !(gCommonData.save.scheduleSteps[other] & SCHEDULE_STEP_DONE_BEFORE)) {
                done = false;
                break;
            }
        }

        if (done && (person != 0xFF)) {
            gCommonData.save.schedulePeople[person] |= 0x10;
        }
    }

    for (i = 0; i < 2; i++) {
        u8 heard = self->steps[step].unk_30[i];

        if (heard != 0xFF) {
            ScheduleData_StepHeard(self, heard);
        }
    }
}
#endif
}
