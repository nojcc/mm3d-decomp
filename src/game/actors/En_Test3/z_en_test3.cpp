/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Test3/z_en_test3.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's Bombers' Notebook
 * event ids (35 and 2 for mm's RECEIVED_PENDANT_OF_MEMORIES and MET_KAFEI), with MM3D's third argument -1.
 * EnTest3_SetMainAction is static (MM3D inlines it). sEnTest3SpeakData is placed at its address (symbols/data.csv).
 * EnTest3_ProcessSchedule_CanTalk passes MM3D's EnTest3_MoveTowardNextPoint a fourth argument, 0, tests
 * scheduleResult > KAFEI_SCH_INSIDE_SAKONS_HIDEOUT where mm tests >= KAFEI_SCH_BECOMING_A_COUPLE, and sets
 * home.rot.y with one conditional expression where mm has an if/else; its sNpcSpeakData (mm's function-local static)
 * is the game's at 0x685830.
 * EnTest3_SetupTalk_NextMessage plays the sigh with MM3D's FUN_00228fcc(&skelAnime, play, 26, 2.0f / 3.0f) (mm's
 * PlayerAnimation_PlayOnceSetSpeed with gPlayerAnim_al_yareyare). EnTest3_HandleTalk_LookAtPeephole: csId is an s8
 * (mm's s16), ACTOR_OBJ_NOZOKI is MM3D's id, CutsceneManager_Queue takes MM3D's second argument 1, and mm's
 * `play->msgCtx.msgMode = MSGMODE_PAUSED` is FUN_00606b1c(MessageMgr_Get()->window, 1). EnTest3_HandleTalk_Event is
 * static (inlined there). */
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

s32 EnTest3_ProcessSchedule_CanTalk(EnTest3* self, PlayState* play, EnTest3ScheduleResultData* schResultData,
                                    ScheduleOutput* scheduleOutput) {
    if (((EnTest3_MoveTowardNextPoint(self, play, schResultData, 0) ||
          (self->scheduleResult > KAFEI_SCH_INSIDE_SAKONS_HIDEOUT)) &&
         ((schResultData->speakDataIndex == 1) || (schResultData->speakDataIndex == 2))) ||
        (schResultData->speakDataIndex == 4)) {
        self->player.actor.home.rot.y =
            (schResultData->speakDataIndex == 4) ? 0x7FFF : self->player.actor.shape.rot.y + 0x8000;
        self->player.stateFlags2 |= PLAYER_STATE2_40000;
        play->tryPlayerCsAction(play, &self->player, PLAYER_CSACTION_NEG1);
    }
    self->speakData = sNpcSpeakData[schResultData->speakDataIndex];
    return true;
}

s32 EnTest3_SetupTalk_NextMessage(EnTest3* self, PlayState* play) {
    u16 textId = self->speakData->textId;

    if ((self->speakData->msgAction == ENTEST3_TALK_END) && CHECK_WEEKEVENTREG(WEEKEVENTREG_KAFEI_ENTRUSTED_LINK)) {
        Message_BombersNotebookQueueEvent(play, BOMBERS_NOTEBOOK_EVENT_MET_KAFEI, -1);
    }
    if (textId == 0xFFFF) {
        // Never happens
        Message_CloseTextbox(play);
    } else if (textId != 0) {
        Message_ContinueTextbox(play, textId);
    }
    if (textId == 0x296B) {
        FUN_00228fcc(&self->player.skelAnime, play, PLAYER_ANIM_AL_YAREYARE, PLAYER_ANIM_ADJUSTED_SPEED);
    }
    return false;
}

static s32 EnTest3_HandleTalk_Event(EnTest3* self, PlayState* play) {
    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        if (self->speakData->textId == 0x145F) {
            CutsceneManager_Stop(self->csId);
            self->csId = CS_ID_GLOBAL_TALK;
            CutsceneManager_Queue(self->csId, 1);
            self->player.focusActor = &GET_PLAYER(play)->actor;
        }
        return true;
    }
    return false;
}

s32 EnTest3_HandleTalk_LookAtPeephole(EnTest3* self, PlayState* play) {
    if (EnTest3_HandleTalk_Event(self, play)) {
        Actor* hideoutObject = SubS_FindActor(play, NULL, ACTORCAT_ITEMACTION, ACTOR_OBJ_NOZOKI);

        if (hideoutObject != NULL) {
            self->player.focusActor = hideoutObject;
        }
        FUN_00606b1c(MessageMgr_Get()->window, 1);
        return true;
    }
    return false;
}
}
