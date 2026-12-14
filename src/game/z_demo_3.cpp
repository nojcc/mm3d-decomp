/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/code/z_demo.c. CutsceneHandler_RunScript, the out-of-line copy. z_demo.cpp keeps a static copy that
 * CutsceneHandler_StartScript inlines. It calls Cutscene_ProcessCommands where mm calls Cutscene_ProcessScript. */
#include "global.h"

extern "C" {

void CutsceneHandler_RunScript(PlayState* play, CutsceneContext* csCtx) {
    if (gCommonData.save.cutsceneIndex >= 0xFFF0) {
        csCtx->curFrame++;
        Cutscene_ProcessCommands(play, csCtx, play->csCtx.script);
    }
}
}
