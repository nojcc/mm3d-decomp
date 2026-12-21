/* armcc 5.04 b82 matched TU. */
/* FUN_00515af4 (0x515AF4): true while no cutscene runs (csCtx.state is CS_STATE_IDLE) and MM3D's csCtx.unk_266 is set
 * (callers EnJg_LullabyIntroCutsceneAction and DmStk_ClockTower_Idle). The CutsceneContext pointer is a local: reading
 * play->csCtx directly loads each field from play (4 words off). Written from the game's code: no zeldaret
 * counterpart. No assert string names the file, so the name is a placeholder. */
#include "global.h"

extern "C" bool FUN_00515af4(PlayState* play) {
    CutsceneContext* csCtx = &play->csCtx;

    if ((csCtx->state == CS_STATE_IDLE) && (csCtx->unk_266 != 0)) {
        return true;
    }
    return false;
}
