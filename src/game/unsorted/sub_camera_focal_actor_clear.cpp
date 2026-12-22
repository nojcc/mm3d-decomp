/* armcc 5.04 b82 matched TU. */
/* FUN_0018eb1c (0x18EB1C): clears the focal actor of sCutsceneMgr.play's third sub-camera when it is its argument.
 * Written from the game's code. */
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

void FUN_0018eb1c(Actor* actor) {
    if (sCutsceneMgr.play->subCameras[2].focalActor == actor) {
        sCutsceneMgr.play->subCameras[2].focalActor = NULL;
    }
}
}
