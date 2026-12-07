/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Time_Tag/z_en_time_tag.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d, and the second argument
 * MM3D's CutsceneManager_IsNext and CutsceneManager_Queue take (include/functions.h). */
#include "game/actors/En_Time_Tag/z_en_time_tag.h"

extern "C" {

void EnTimeTag_SoaringEngraving_StartCutscene(EnTimeTag* self, PlayState* play) {
    if (CutsceneManager_GetCurrentCsId() == CS_ID_GLOBAL_TALK) {
        CutsceneManager_Stop(CS_ID_GLOBAL_TALK);
        CutsceneManager_Queue(self->actor.csId, 1);
    } else if (CutsceneManager_IsNext(self->actor.csId, 0)) {
        CutsceneManager_Start(self->actor.csId, &self->actor);
        self->actionFunc = EnTimeTag_SoaringEngraving_GetSong;
    } else {
        CutsceneManager_Queue(self->actor.csId, 1);
    }
}

void FUN_00384ffc(EnTimeTag* self, PlayState* play) {
    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        Message_CloseTextbox(play);
        self->actionFunc = EnTimeTag_SoaringEngraving_Wait;
    }
}
void EnTimeTag_SoaringEngraving_Wait(EnTimeTag* self, PlayState* play) {
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        if (self->actor.textId == 0) {
            self->actionFunc = EnTimeTag_SoaringEngraving_StartCutscene;
        } else {
            self->actionFunc = FUN_00384ffc;
        }
    } else if ((self->actor.xzDistToPlayer < 100.0f) && Player_IsFacingActor(&self->actor, 0x3000, play) &&
               (Flags_GetSwitch(play, TIMETAG_SOARING_GET_SWITCH_FLAG(&self->actor)) ||
                CHECK_QUEST_ITEM(QUEST_SONG_SOARING))) {
        self->actor.flags |= ACTOR_FLAG_ATTENTION_ENABLED;
        Actor_OfferTalk(&self->actor, play, 110.0f);
    }
}
}
