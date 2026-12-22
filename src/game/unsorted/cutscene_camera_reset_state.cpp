/* armcc 5.04 b82 matched TU. */
/* FUN_001ae1a0 (0x1AE1A0): sets sCurCsCamera's state to 0 unless it is 999 or 3 (Cutscene_ProcessCommands calls it).
 * Written from the game's code. */
#include "global.h"

extern "C" {

extern CutsceneCamera* sCurCsCamera;

void FUN_001ae1a0(void) {
    if (sCurCsCamera->state != 999 && sCurCsCamera->state != 3) {
        sCurCsCamera->state = 0;
    }
}
}
