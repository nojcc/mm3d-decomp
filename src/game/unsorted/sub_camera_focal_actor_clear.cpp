/* armcc 5.04 b82 matched TU. */
/* FUN_0018eb1c (0x18EB1C): clears the focal actor of sCutsceneMgr.play's third sub-camera when it is its argument.
 * Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_0018eb1c(Actor* actor) {
    if (sCutsceneMgr.play->subCameras[2].focalActor == actor) {
        sCutsceneMgr.play->subCameras[2].focalActor = NULL;
    }
}
}
