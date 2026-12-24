/* armcc 5.04 b82 matched TU. */
/* FUN_001ad960 (0x1AD960): whether a cutscene is playing or sCutsceneMgr has one. Written from the game's code. */
#include "global.h"

extern "C" {

bool FUN_001ad960(PlayState* play) {
    if (Play_InCsMode(play) || sCutsceneMgr.csId != CS_ID_NONE) {
        return true;
    }
    return false;
}
}
