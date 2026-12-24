/* armcc 5.04 b82 matched TU. */
/* After zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/code/z_eventmgr.c, whose sCutsceneMgr layout it keeps. FUN_001bee4c (0x1BEE4C) is MM3D's: whether a cutscene
 * is running (sCutsceneMgr.csId is not CS_ID_NONE); callers FUN_001b3a28, EnPoFusen_Pop and 0x2CC554. No zeldaret
 * function has this body. */
#include "global.h"

extern "C" {

s32 FUN_001bee4c(void) {
    return sCutsceneMgr.csId != CS_ID_NONE;
}
}
