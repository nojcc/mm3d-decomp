/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Suttari/z_en_suttari.c.
 * func_80BAD004 in its own unit. `this` is `self`. Its own copy of the schedule, so the matched functions
 * keep theirs. The talk distance is 200, and the text is 0x2A3A. Where mm calls Actor_MoveWithGravity, the
 * game sets unk_B30 and copies world.pos to unk_B24.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "game/actors/En_Suttari/z_en_suttari.h"

extern "C" {

#ifdef NON_MATCHING
// 2 words off, same size. The game sets unk_B30 through r0; armcc uses r1. The three position copies match.
void func_80BAD004(EnSuttari* self, PlayState* play) {
    ScheduleOutput scheduleOutput;

    self->timePathTimeSpeed = R_TIME_SPEED + gCommonData.save.timeSpeedOffset;
    if (!Schedule_RunScript(play, sEnSuttariScheduleScript, &scheduleOutput) ||
        ((self->scheduleResult != scheduleOutput.result) && !func_80BABF64(self, play, &scheduleOutput))) {
        self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
        scheduleOutput.result = 0;
    } else {
        self->actor.flags |= ACTOR_FLAG_ATTENTION_ENABLED;
    }
    self->scheduleResult = scheduleOutput.result;
    func_80BAC2FC(self, play);
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        Message_StartTextbox(play, 0x2A3A, &self->actor);
        self->actionFunc = func_80BAD130;
    } else if ((self->actor.xzDistToPlayer < 200.0f) || self->actor.isLockedOn) {
        Actor_OfferTalkNearColChkInfoCylinder(&self->actor, play);
    }
    self->unk_B30 = true;
    CopyF32(&self->unk_B24.x, &self->actor.world.pos.x);
    CopyF32(&self->unk_B24.y, &self->actor.world.pos.y);
    CopyF32(&self->unk_B24.z, &self->actor.world.pos.z);
}
#endif
}
