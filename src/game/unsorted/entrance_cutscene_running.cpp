/* armcc 5.04 b82 matched TU. */
/* FUN_001bfde4 (0x1BFDE4): returns whether the cutscene manager's cutscene is the entrance cutscene and is not -1.
 * Written from the game's code. */
#include "global.h"

typedef struct CutsceneManager {
    /* 0x00 */ s16 csId;
} CutsceneManager;

extern "C" {

extern CutsceneManager sCutsceneMgr;

s32 FUN_001bfde4(void) {
    s16 csId = sCutsceneMgr.csId;

    if (CutsceneManager_FindEntranceCsId() == csId && csId != -1) {
        return 1;
    }
    return 0;
}
}
