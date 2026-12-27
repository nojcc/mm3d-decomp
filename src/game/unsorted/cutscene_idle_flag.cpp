/* armcc 5.04 b82. FUN_00515af4 is NON_MATCHING: see the comment on it. */
/* FUN_00515af4 (0x515AF4): true while no cutscene runs (csCtx.state is CS_STATE_IDLE) and MM3D's csCtx.unk_266 is set
 * (callers EnJg_LullabyIntroCutsceneAction and DmStk_ClockTower_Idle). Written from the game's code: no zeldaret
 * counterpart. No assert string names the file, so the name is a placeholder. */
#include "global.h"

#ifdef NON_MATCHING
// About 4 words off. It matches with the cutscene context in a local, whose only reason is the registers, which is
// steering (CONTRIBUTING section 6).
extern "C" bool FUN_00515af4(PlayState* play) {
    if ((play->csCtx.state == CS_STATE_IDLE) && (play->csCtx.unk_266 != 0)) {
        return true;
    }
    return false;
}
#endif
