/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Time_Tag/z_en_time_tag.c.
 * EnTimeTag_KickOut_WaitForTrigger in its own unit: defining it in z_en_time_tag.cpp reschedules
 * EnTimeTag_KickOut_WaitForTime. It also returns when the open window already has its text. The two week-event
 * checks are nested. Written as one condition, armcc tests both bits at once; the bytes test them separately. */
#include "game/actors/En_Time_Tag/z_en_time_tag.h"

extern "C" {

void EnTimeTag_KickOut_WaitForTrigger(EnTimeTag* self, PlayState* play) {
    if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_KICKOUT_WAIT)) {
        if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_KICKOUT_TIME_PASSED) &&
            ((u16)MessageMgr_Get()->window->textId != (u16)(0x1883 + TIMETAG_KICKOUT_GET_TEXT(&self->actor)))) {
            Player_SetCsActionWithHaltedActors(play, &self->actor, PLAYER_CSACTION_WAIT);
            Message_StartTextbox(play, 0x1883 + TIMETAG_KICKOUT_GET_TEXT(&self->actor), NULL);
            self->actionFunc = EnTimeTag_KickOut_Transition;
        }
    }
}
}
