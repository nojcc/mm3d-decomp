/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Test4/z_en_test4.c.
 * EnTest4_HandleDayNightSwap. `this` is `self`; the cutscene ids are tested with < 0 and >= 0, as the game does
 * (0x317DE4, 0x317EE0), where mm has <= and > CS_ID_NONE. MM3D's: mm's sCsIdList and sCurCsId are in the play state,
 * the time is also kept in unk_036A2, Environment_NewDay is called only if D_00685A50 is set (0x317E6C), unk_208 is
 * cleared with the cutscene timer (0x317F1C), the text ids are unsigned (0x317DD0), and the morning's sound is another
 * one than mm's NA_SE_EV_CHICKEN_CRY_M (0x317F38).
 * Both sounds are played by Audio_PlaySfx_AtPos with no position (0x317F04, 0x317F3C), where mm calls Audio_PlaySfx
 * and Audio_PlaySfx_2. */
#include "game/actors/En_Test4/z_en_test4.h"

extern "C" {

void EnTest4_HandleDayNightSwap(EnTest4* self, PlayState* play) {
    // "Night of ..."
    static u16 sNightOfTextIds[] = { 0x1BB4, 0x1BB5, 0x1BB6 };
    // "Dawn of ..." (Note: first two message are the same)
    static u16 sDawnOfTextIds[] = { 0x1BB2, 0x1BB2, 0x1BB3 };

    if (self->daytimeIndex != THREEDAY_DAYTIME_NIGHT) {
        // Previously day, turning night
        FUN_0017e958(play, sNightOfTextIds[CURRENT_DAY - 1]);
    } else if ((play->enTest4CsIdList[self->daytimeIndex] < 0) || (play->actorCtx.flags & ACTORCTX_FLAG_TELESCOPE_ON)) {
        // Previously night, turning day, without a cutscene
        Sram_IncrementDay();
        gCommonData.save.time = CLOCK_TIME(6, 0);
        gCommonData.unk_036A2 = CLOCK_TIME(6, 0);
        FUN_00545b98(play, CURRENT_DAY);
        FUN_0017e958(play, sDawnOfTextIds[CURRENT_DAY - 1]);
        DAT_00688650 = SCENESEQ_MORNING;
        FUN_0014db80(play);
        if (D_00685A50) {
            Environment_NewDay((struct EnvironmentContext*)play->unk_86B0);
        }
        self->actionFunc = FUN_0058aff8;
    }

    if (gCommonData.cutsceneTrigger == 0) {
        // No scripted cutscene
        if ((play->enTest4CsIdList[self->daytimeIndex] >= 0) && !(play->actorCtx.flags & ACTORCTX_FLAG_TELESCOPE_ON)) {
            // Day-Night transition cutscene
            self->actionFunc = EnTest4_HandleCutscene;
            play->sCurCsId = play->enTest4CsIdList[self->daytimeIndex];
            self->transitionCsTimer = 0;
            self->unk_208 = 0;
            SET_EVENTINF(EVENTINF_17);
        } else if (self->daytimeIndex == THREEDAY_DAYTIME_NIGHT) {
            // Previously night, turning day, without cutscene
            Audio_PlaySfx_AtPos(NULL, 0x100042B);
        } else {
            // Previously day, turning night, without cutscene
            Audio_PlaySfx_AtPos(NULL, NA_SE_EV_DOG_CRY_EVENING);
        }
    } else {
        // In a scripted cutscene
        self->actionFunc = FUN_0058aff8;
        if (self->daytimeIndex == THREEDAY_DAYTIME_NIGHT) {
            self->daytimeIndex = THREEDAY_DAYTIME_DAY;
        } else {
            self->daytimeIndex = THREEDAY_DAYTIME_NIGHT;
        }

        gCommonData.save.time += CLOCK_TIME_MINUTE;
        gCommonData.unk_036A2 = gCommonData.save.time;
        self->prevTime = CURRENT_TIME;
    }
}
}
