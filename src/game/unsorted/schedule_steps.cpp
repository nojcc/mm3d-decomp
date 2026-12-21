/* armcc 5.04 b82 matched TU. */
/* FUN_001c10c8 (0x1C10C8): a Bombers' Notebook step's word in the save, SaveData.scheduleSteps[step]
 * (include/z3Dschedule.h); its first argument, the notebook's object, is not read. FUN_0018efd0 (0x18EFD0) returns
 * the notebook's data, gScheduleData. FUN_005b5144 (0x5B5144) is an event's state in the save,
 * SaveData.scheduleEvents[event], with the same unread first argument. FUN_001b3fd4 (0x1B3FD4) is a person's word,
 * SaveData.schedulePeople[person], likewise; FUN_005b5090 (0x5B5090) moves a person's
 * SCHEDULE_PERSON_LISTED field from 2 to 4 through it (inlined) and returns whether it did. FUN_001c0f50 (0x1C0F50)
 * sets SCHEDULE_STEP_HEARD_SHOWN in a step's word through FUN_001c10c8 (inlined) and returns whether it was newly set;
 * FUN_001c0f80 (0x1C0F80) does the same with SCHEDULE_STEP_STAMPED, FUN_001b3fec (0x1B3FEC) with
 * SCHEDULE_STEP_FAILED_SHOWN, and FUN_001b3f68 (0x1B3F68) with SCHEDULE_PERSON_NAMED in a person's word. Written from
 * the game's code: no zeldaret counterpart. No assert string names the file, so the name is a placeholder. */
#include "global.h"

extern "C" {

u16* FUN_001c10c8(void* schedule, s32 step) {
    return &gCommonData.save.scheduleSteps[step];
}

bool FUN_001c0f50(void* schedule, s32 step) {
    u16* stepFlags = FUN_001c10c8(schedule, step);

    if (!(*stepFlags & SCHEDULE_STEP_HEARD_SHOWN)) {
        *stepFlags |= SCHEDULE_STEP_HEARD_SHOWN;
        return true;
    }
    return false;
}

bool FUN_001c0f80(void* schedule, s32 step) {
    u16* stepFlags = FUN_001c10c8(schedule, step);

    if (!(*stepFlags & SCHEDULE_STEP_STAMPED)) {
        *stepFlags |= SCHEDULE_STEP_STAMPED;
        return true;
    }
    return false;
}

bool FUN_001b3fec(void* schedule, s32 step) {
    u16* stepFlags = FUN_001c10c8(schedule, step);

    if (!(*stepFlags & SCHEDULE_STEP_FAILED_SHOWN)) {
        *stepFlags |= SCHEDULE_STEP_FAILED_SHOWN;
        return true;
    }
    return false;
}

u16* FUN_001b3fd4(void* schedule, s32 person) {
    return &gCommonData.save.schedulePeople[person];
}

bool FUN_001b3f68(void* schedule, s32 person) {
    u16* personFlags = FUN_001b3fd4(schedule, person);

    if (!(*personFlags & SCHEDULE_PERSON_NAMED)) {
        *personFlags |= SCHEDULE_PERSON_NAMED;
        return true;
    }
    return false;
}

bool FUN_005b5090(void* schedule, s32 person) {
    u16* personFlags = FUN_001b3fd4(schedule, person);

    if ((*personFlags & SCHEDULE_PERSON_LISTED) != 2) {
        return false;
    }
    *personFlags = (*personFlags & ~SCHEDULE_PERSON_LISTED) | 4;
    return true;
}

ScheduleData* FUN_0018efd0(void) {
    return &gScheduleData;
}

ScheduleEventState* FUN_005b5144(void* schedule, s32 event) {
    return &gCommonData.save.scheduleEvents[event];
}
}
