/* armcc 5.04 b82 matched TU. */
/* FUN_00138954 (0x138954): as mm's Cutscene_InitContext: clears the cutscene context and the cue types. Written from
 * the game's code. */
#include "global.h"

extern "C" {

void FUN_00138954(PlayState* play, CutsceneContext* csCtx) {
    csCtx->state = 0;
    csCtx->curFrame = 0;
    csCtx->timer = 0.0f;
    play->csCtx.scriptListCount = 0;
    play->csCtx.scriptIndex = 0;
    memset(sCueTypeList, 0, sizeof(sCueTypeList));
    D_006688A0.unk_02 = 0;
    csCtx->unk_265[0] = 0;
    sCutsceneCameraInfo.camera = NULL;
}
}
