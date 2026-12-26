/* armcc 5.04 b82 matched TU. */
/* FUN_001bb184 (0x1BB184): the index of the schedule's person with an id, or 0xFF. Written from the game's code. */
#include "global.h"

static inline u16 GetPersonId(const SchedulePerson* person) {
    return person->id;
}

extern "C" s32 FUN_001bb184(ScheduleData* self, u16 id) {
    for (s32 i = 0; i < 28; i++) {
        if (GetPersonId(&self->people[i]) == id) {
            return i;
        }
    }
    return 0xFF;
}
