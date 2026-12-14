/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Time_Tag/z_en_time_tag.c.
 * EnTimeTag_RooftopOath_Wait, in its own unit so the matched functions in z_en_time_tag.cpp are left alone.
 * `this` is `self`. CutsceneManager_Queue takes 1. The ocarina mode is ended, then FUN_001d8a2c(0). */
#include "game/actors/En_Time_Tag/z_en_time_tag.h"

extern "C" {

void EnTimeTag_RooftopOath_Wait(EnTimeTag* self, PlayState* play) {
    Actor* thisx = &self->actor;

    if ((play->msgCtx.ocarinaMode == OCARINA_MODE_EVENT) && (play->msgCtx.lastPlayedSong == OCARINA_SONG_OATH)) {
        if (self->actor.csId != CS_ID_NONE) {
            self->actionFunc = EnTimeTag_RooftopOath_Cutscene;
            CutsceneManager_Queue(thisx->csId, 1);
            gCommonData.timerStates[TIMER_ID_MOON_CRASH] = TIMER_STATE_OFF;
        }
        play->msgCtx.ocarinaMode = OCARINA_MODE_END;
        FUN_001d8a2c(0);
    }
}
}
