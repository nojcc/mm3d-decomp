/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Pst/z_en_pst.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d. EnPst_ProcessScheduleOutput,
 * EnPst_SetOfferItemModeOnScreen and EnPst_HandleSchedule are static: MM3D inlines them. mm's sScheduleScripts is
 * sEnPstScheduleScripts, data at 0x00681BE4. */
#include "game/actors/En_Pst/z_en_pst.h"

extern "C" {

static s32 EnPst_SetOfferItemModeOnScreen(EnPst* self, PlayState* play, ScheduleOutput* scheduleOutput) {
    SubS_SetOfferMode(&self->stateFlags, SUBS_OFFER_MODE_ONSCREEN, SUBS_OFFER_MODE_MASK);
    return true;
}

static s32 EnPst_ProcessScheduleOutput(EnPst* self, PlayState* play, ScheduleOutput* scheduleOutput) {
    s32 ret = false;

    self->stateFlags = 0;

    switch (scheduleOutput->result) {
        case POSTBOX_SCH_AVAILABLE:
            ret = EnPst_SetOfferItemModeOnScreen(self, play, scheduleOutput);
            break;

        case POSTBOX_SCH_CHECKED_BY_POSTMAN:
            ret = true;
            break;

        default:
            break;
    }
    return ret;
}

static void EnPst_HandleSchedule(EnPst* self, PlayState* play) {
}

void EnPst_FollowSchedule(EnPst* self, PlayState* play) {
    s16 params = self->actor.params;
    ScheduleOutput scheduleOutput;

    if (!Schedule_RunScript(play, sEnPstScheduleScripts[params], &scheduleOutput) ||
        ((self->scheduleResult != scheduleOutput.result) &&
         !EnPst_ProcessScheduleOutput(self, play, &scheduleOutput))) {
        self->actor.shape.shadowDraw = NULL;
        self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
        scheduleOutput.result = POSTBOX_SCH_NONE;
    } else {
        self->actor.shape.shadowDraw = ActorShadow_DrawCircle;
        self->actor.flags |= ACTOR_FLAG_ATTENTION_ENABLED;
    }
    self->scheduleResult = scheduleOutput.result;
    EnPst_HandleSchedule(self, play);
}
}
