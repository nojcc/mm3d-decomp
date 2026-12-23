/* armcc 5.04 b82 matched TU. */
/* FUN_0034226c (0x34226C): as mm's func_80C07230: stops the cutscene 125 or starts 124 with func_80C072D0. Written from
 * the game's code. */
#include "global.h"
#include "game/actors/Bg_Ikninside/z_bg_ikninside.h"

extern "C" {

void FUN_0034226c(BgIkninside* self, PlayState* play) {
    if (CutsceneManager_GetCurrentCsId() == 125) {
        CutsceneManager_Stop(125);
    } else if (CutsceneManager_IsNext(124, 0)) {
        func_800E0348(play->cameraPtrs[0]);
        self->actionFunc = func_80C072D0;
        return;
    }
    CutsceneManager_Queue(124, 0);
}
}
