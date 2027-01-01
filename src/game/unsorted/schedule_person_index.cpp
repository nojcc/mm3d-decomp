/* armcc 5.04 b82. FUN_001bb184 is NON_MATCHING: see the comment on it. */
/* FUN_001bb184 (0x1BB184): the index of the schedule's person with an id, or 0xFF. Written from the game's code. */
#include "global.h"

#ifdef NON_MATCHING
// About 15 words off. It matches with the id read through a getter that nothing shows the game has, which is steering
// (CONTRIBUTING section 6).
extern "C" s32 FUN_001bb184(ScheduleData* self, u16 id) {
    for (s32 i = 0; i < 28; i++) {
        if (self->people[i].id == id) {
            return i;
        }
    }
    return 0xFF;
}
#endif

// FUN_001bb1bc (0x1BB1BC): writes the indices of the steps with an id in unk_48 to steps, at most max of them, and
// returns how many.
extern "C" s32 FUN_001bb1bc(ScheduleData* self, u16 id, s32* steps, s32 max) {
    s32 count = 0;

    if (max != 0) {
        for (s32 i = 0; i < SCHEDULE_STEP_COUNT; i++) {
            if (self->steps[i].unk_48[0] == id || self->steps[i].unk_48[1] == id || self->steps[i].unk_48[2] == id) {
                steps[count++] = i;
                if (count >= max) {
                    break;
                }
            }
        }
    }
    return count;
}
