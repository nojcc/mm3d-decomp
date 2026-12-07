/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Test3/z_en_test3.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's Bombers' Notebook
 * event ids (35 and 2 for mm's RECEIVED_PENDANT_OF_MEMORIES and MET_KAFEI), with MM3D's third argument -1.
 * EnTest3_SetMainAction is static (MM3D inlines it). sEnTest3SpeakData is placed at its address (symbols/data.csv). */
#include "game/actors/En_Test3/z_en_test3.h"

extern "C" {

static s32 EnTest3_SetMainAction(EnTest3* self, EnTest3ActionFunc actionFunc) {
    if (actionFunc == self->mainActionFunc) {
        return false;
    } else {
        self->mainActionFunc = actionFunc;
        self->bellTimer = 0;
        self->scheduleResult = KAFEI_SCH_NONE;
        return true;
    }
}

void EnTest3_Action_GivePendant(EnTest3* self, PlayState* play) {
    if (Actor_TalkOfferAccepted(&self->player.actor, &play->state)) {
        EnTest3_SetMainAction(self, EnTest3_Action_HandleTalk);
        self->player.focusActor = &GET_PLAYER(play)->actor;
        SET_WEEKEVENTREG(WEEKEVENTREG_KAFEI_ENTRUSTED_LINK);
        Message_BombersNotebookQueueEvent(play, BOMBERS_NOTEBOOK_EVENT_RECEIVED_PENDANT_OF_MEMORIES, -1);
        Message_BombersNotebookQueueEvent(play, BOMBERS_NOTEBOOK_EVENT_MET_KAFEI, -1);
    } else {
        Actor_OfferTalkExchange(&self->player.actor, play, 9999.9f, 9999.9f, PLAYER_IA_MINUS1);
        self->speakData = &sEnTest3SpeakData[6];
        self->player.actor.textId = self->speakData->textId;
        self->player.actor.flags |= (ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_FRIENDLY);
    }
}
}
