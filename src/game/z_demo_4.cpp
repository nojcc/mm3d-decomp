/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/code/z_demo.c. CutsceneCmd_DestinationDefault is NON_MATCHING: see the comment on it. */
#include "global.h"

extern "C" {

#ifdef NON_MATCHING
// MM3D's: FUN_001b171c when the fill color's alpha is 255 (0x1B1598 to 0x1B15BC); types 3 and 4 do the same as the
// default (0x1B15EC to 0x1B15F4); the index is compared with 1 (0x1B1690); unk_C535 is cleared (0x1B16A0); and
// FUN_001c10f0 on the cutscene's camera (0x1B166C to 0x1B167C). 17 words off, all registers: cmd and the 4 are in r6
// and r7, here in r5 and r6, and gCommonData is in r5, here in r7 (0x1B1588).
void CutsceneCmd_DestinationDefault(PlayState* play, CutsceneContext* csCtx, CsCmdDestination* cmd) {
    csCtx->state = CS_STATE_RUN_UNSTOPPABLE;
    Play_DisableMotionBlur();
    FUN_001b2574(false);
    gCommonData.cutsceneTransitionControl = 1;

    if (play->screenFillColor[3] == 0xFF) {
        FUN_001b171c(0, 9, 0.0f, 0.0f, 0.0f, 1.0f);
    }

    if ((gCommonData.setup != 0) && (csCtx->curFrame != cmd->startFrame)) {
        gCommonData.hudVisibilityForceButtonAlphasByStatus = true;
    }

    gCommonData.save.cutsceneIndex = 0;

    if ((cmd->type == CS_DESTINATION_DEFAULT) || (cmd->type == 3) || (cmd->type == 4)) {
        play->nextEntrance = play->csCtx.scriptList[play->csCtx.scriptIndex].nextEntrance;
        gCommonData.nextCutsceneIndex = 0;
        play->transitionTrigger = TRANS_TRIGGER_START;

        if (gCommonData.setup != 1) {
            Scene_SetExitFade(play);
        } else {
            D_006688A0.openingEntranceIndex++;
            if (D_006688A0.openingEntranceIndex > 1) {
                D_006688A0.openingEntranceIndex = 0;
            }
            play->transitionType = TRANS_TYPE_FADE_BLACK_FAST;
            play->unk_C535 = 0;
        }

        if ((play->nextEntrance & 0xF) > 0) {
            gCommonData.nextCutsceneIndex = (play->nextEntrance & 0xF) + 0xFFEF;
        }

        play->nextEntrance &= ~0xF;

        if (sCutsceneCameraInfo.camera != NULL) {
            FUN_001c10f0(sCutsceneCameraInfo.camera);
        }
    }
}
#endif
}
