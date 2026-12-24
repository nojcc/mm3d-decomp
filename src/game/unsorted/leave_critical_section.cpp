/* armcc 5.04 b82 matched TU. */
/* FUN_00140804 (0x140804): leaves a critical section, through FUN_00192c40. Its own unit, so that armcc does not inline
 * the callee. Written from the game's code. */
#include "global.h"
#include "grezzo/os_scoped_lock.h"

extern "C" {

void FUN_00140804(OsCriticalSection* cs) {
    FUN_00192c40(cs);
}
}
