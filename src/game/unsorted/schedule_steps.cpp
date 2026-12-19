/* armcc 5.04 b82 matched TU. */
/* FUN_001c10c8 (0x1C10C8): a Bombers' Notebook step's word in the save, SaveData.scheduleSteps[step]
 * (include/z3Dschedule.h); its first argument, the notebook's object, is not read. Written from the game's code: no
 * zeldaret counterpart. No assert string names the file, so the name is a placeholder. */
#include "global.h"

extern "C" {

u16* FUN_001c10c8(void* schedule, s32 step) {
    return &gCommonData.save.scheduleSteps[step];
}
}
