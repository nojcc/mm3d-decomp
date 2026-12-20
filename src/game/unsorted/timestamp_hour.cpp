/* armcc 5.04 b82 matched TU. */
/* FUN_001bd1b4 (0x1BD1B4): the hour of the day from a time in milliseconds. Play_SaveAtStatue is one of its five
 * callers. Written from the game's code: no zeldaret counterpart. No assert string names the file, so the name is a
 * placeholder.
 *
 * Game code, though it looks like an inlined SDK date-time helper: the constant it adds is 730,119 days (year 1 to
 * 2000) in milliseconds, which cannot change the hour, and the final % 24 is redundant. The SDK was built with
 * RVCT 4.1 (docs/sdk.md); this matches with the game's compiler, it has no system call or nn name, and the progress
 * categories count it as the game's. */
#include "global.h"

extern "C" {

s32 FUN_001bd1b4(const s64* time) {
    s32 msInDay = (*time + 63082281600000LL) % 86400000;
    return msInDay / 3600000 % 24;
}
}
