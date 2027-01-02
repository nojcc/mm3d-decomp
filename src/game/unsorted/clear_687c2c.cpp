/* FUN_0012a724 (0x12A724): clears the two words at D_00687C2C, the data right after sCutsceneMgr (where mm's
 * z_eventmgr.c keeps sSceneCutsceneList and sSceneCutsceneCount; FUN_0014ee5c reads both as counts), the second
 * first.
 * 0x15E914 has the same bytes for other data. graph.cpp's code by an unreliable attribution. Written from the
 * game's code: no zeldaret function has this body. */
#include "global.h"

extern "C" void FUN_0012a724(void) {
    D_00687C2C.unk_4 = 0;
    D_00687C2C.unk_0 = 0;
}
