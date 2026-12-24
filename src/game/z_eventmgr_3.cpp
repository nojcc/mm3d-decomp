/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_eventmgr.c.
 * CutsceneManager_StartWithPlayerCsAndSetFlag, in its own unit so the matched function in z_eventmgr.cpp is left
 * alone. sCutsceneMgr keeps mm's layout. The started-id test is `>= 0` (mm tests `> CS_ID_NONE`). */
#include "global.h"

#define CS_START_1 1
#define CS_START_2 2

extern "C" {

s16 CutsceneManager_StartWithPlayerCsAndSetFlag(s16 csId, Actor* actor) {
    s16 startCsId = CutsceneManager_Start(csId, actor);

    if (startCsId >= 0) {
        Player_SetCsActionWithHaltedActors(sCutsceneMgr.play, NULL, PLAYER_CSACTION_WAIT);
        if (sCutsceneMgr.length == 0) {
            CutsceneManager_Stop(sCutsceneMgr.csId);
        }
        if (actor != NULL) {
            actor->flags |= ACTOR_FLAG_FREEZE_EXCEPTION;
            sCutsceneMgr.startMethod = CS_START_2;
        } else {
            sCutsceneMgr.startMethod = CS_START_1;
        }
    }
    return startCsId;
}
}
