/* armcc 5.04 b82 matched TU. */
/* The SDK's lock that its holder can take again (OsCriticalSection, include/z3Dgfx.h; docs/frame.md "The GSP interrupt
 * lock"): its initialisation (FUN_0013c6ac) frees the event and clears the holder; leave gives the event back at the
 * holder's last nested entry. Written from the game's code. No assert string names the file, so the name is a
 * placeholder. */
#include "global.h"

extern "C" {

void FUN_0013c6ac(OsCriticalSection* cs) {
    FUN_001218d8(&cs->event);
    cs->ownerTls = 0;
    cs->count = 0;
}

void FUN_00192c40(OsCriticalSection* cs) {
    if (--cs->count == 0) {
        cs->ownerTls = 0;
        FUN_0013c524(cs);
    }
}
}
