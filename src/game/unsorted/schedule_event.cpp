/* armcc 5.04 b82 NON_MATCHING. */
/* ScheduleData_Event (0x1C0FB0): applies an event to the schedule's data, or appends it to the queue. Its callers pass
 * a halfword of the schedule or a word as the last argument (0x1D26DC, 0x309F7C). Written from the game's code. */
#include "global.h"

extern "C" {

#ifdef NON_MATCHING
// About 15 words off: the game keeps the last argument in s16 across the calls (0x1C0FC8), where armcc uses a core
// register.
void ScheduleData_Event(ScheduleEventQueue* queue, s32 kind, s32 operation, s32 step, s32 arg4) {
    ScheduleData* data = FUN_0018efd0();
    ScheduleQueuedEvent* event;

    if (kind == 0) {
        switch (operation) {
            case 0:
                if (step == SCHEDULE_STEP_COUNT - 1) {
                    ScheduleData_StepKnown(data, SCHEDULE_STEP_COUNT - 1);
                    FUN_001c0f50(data, SCHEDULE_STEP_COUNT - 1);
                    return;
                }
                ScheduleData_StepKnown(data, step);
                break;

            case 1:
                ScheduleData_StepHeard(data, step);
                break;

            case 3:
                if (step == SCHEDULE_STEP_COUNT - 1) {
                    ScheduleData_StepDone(data, SCHEDULE_STEP_COUNT - 1);
                    FUN_001c0f80(data, SCHEDULE_STEP_COUNT - 1);
                    FUN_001c1090(data, 2);
                    return;
                }
                break;
        }
    }

    event = &queue->events[++queue->last];
    event->kind = kind;
    event->operation = operation;
    event->step = step;
    event->unk_4 = arg4;
}
#endif
}
