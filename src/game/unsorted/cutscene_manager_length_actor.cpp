/* armcc 5.04 b82 matched TU. */
/* FUN_0048eb70 (0x48EB70): sets the running cutscene's length in sCutsceneMgr, when one is running
 * (ObjLightblock_PlayCutscene calls it). FUN_002f4974 (0x2F4974): the running cutscene's actor in sCutsceneMgr, or
 * NULL when none is running. Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_0048eb70(s16 length) {
    if (sCutsceneMgr.csId != CS_ID_NONE) {
        sCutsceneMgr.length = length;
    }
}

Actor* FUN_002f4974(void) {
    if (sCutsceneMgr.csId != CS_ID_NONE) {
        return sCutsceneMgr.targetActor;
    }
    return NULL;
}
}
