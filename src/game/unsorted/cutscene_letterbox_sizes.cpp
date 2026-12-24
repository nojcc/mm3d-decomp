/* armcc 5.04 b82 matched TU. */
/* FUN_00619704 (0x619704): sets three global cutscene entries' letterbox size to D_006A0140. Written from the
 * game's code. */
#include "global.h"

extern "C" {

void FUN_00619704(void) {
    sGlobalCutsceneEntries[7].letterboxSize = sGlobalCutsceneEntries[6].letterboxSize =
        sGlobalCutsceneEntries[3].letterboxSize = D_006A0140;
}
}
