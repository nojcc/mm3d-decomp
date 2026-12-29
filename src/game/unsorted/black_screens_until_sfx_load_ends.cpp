/* armcc 5.04 b82 matched TU. */
/* FUN_00174264 (0x174264): fills both screens with black, then waits until FUN_0015a3dc says that the sound manager is
 * done. FUN_0015e814 stores its address. Written from the game's code: no zeldaret counterpart. */
#include "global.h"
#include "z3Daudio.h"

extern "C" {

void FUN_00174264(void) {
    FUN_001b171c(1, 0, 0.0f, 0.0f, 0.0f, 1.0f);
    FUN_001b171c(0, 0, 0.0f, 0.0f, 0.0f, 1.0f);

    while (!FUN_0015a3dc(&SfxPlayMgr::Get())) {
        svcSleepThread(0);
    }
}
}
