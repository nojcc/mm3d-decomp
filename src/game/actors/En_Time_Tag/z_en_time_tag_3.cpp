/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Time_Tag/z_en_time_tag.c.
 * EnTimeTag_KickOut_Transition in its own unit so it does not reschedule the matched functions in z_en_time_tag.cpp.
 * The text state may also be TEXT_STATE_NONE, and the transition waits until timer passes 30. */
#include "game/actors/En_Time_Tag/z_en_time_tag.h"

extern "C" {

void EnTimeTag_KickOut_Transition(EnTimeTag* self, PlayState* play) {
    s32 textState = Message_GetState(&play->msgCtx);

    if ((textState == TEXT_STATE_NONE) || (textState == TEXT_STATE_EVENT)) {
        if (++self->timer <= 30) {
            return;
        }
        play->nextEntrance = play->setupExitList[TIMETAG_KICKOUT_GET_EXIT_INDEX(&self->actor)];
        play->transitionTrigger = TRANS_TRIGGER_START;
        if (TIMETAG_GET_TYPE(&self->actor) == TIMETAG_KICKOUT_DOOR) {
            Actor_PlaySfx(&self->actor, NA_SE_OC_DOOR_OPEN);
        }
        self->actionFunc = EnTimeTag_KickOut_DoNothing;
    }
}
}
