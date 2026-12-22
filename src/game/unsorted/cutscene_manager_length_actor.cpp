/* armcc 5.04 b82 matched TU. */
/* FUN_0048eb70 (0x48EB70): sets the running cutscene's length in sCutsceneMgr, when one is running
 * (ObjLightblock_PlayCutscene calls it). FUN_002f4974 (0x2F4974): the running cutscene's actor in sCutsceneMgr, or
 * NULL when none is running. Written from the game's code. */
#include "global.h"

// sCutsceneMgr, as src/game/z_eventmgr_4.cpp declares it.
typedef struct CutsceneManager {
    /* 0x00 */ s16 csId;
    /* 0x02 */ s16 length;
    /* 0x04 */ s16 endCsId;
    /* 0x06 */ s16 subCamId;
    /* 0x08 */ Actor* targetActor;
    /* 0x0C */ s32 startMethod;
    /* 0x10 */ PlayState* play;
    /* 0x14 */ s16 retCamId;
    /* 0x16 */ s16 isCameraStored;
} CutsceneManager;

extern "C" {

extern CutsceneManager sCutsceneMgr;

void FUN_0048eb70(s16 length) {
    if (sCutsceneMgr.csId != CS_ID_NONE) {
        sCutsceneMgr.length = length;
    }
}

extern CutsceneManager sCutsceneMgr;

Actor* FUN_002f4974(void) {
    if (sCutsceneMgr.csId != CS_ID_NONE) {
        return sCutsceneMgr.targetActor;
    }
    return NULL;
}
}
