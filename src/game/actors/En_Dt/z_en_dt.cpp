/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Dt/z_en_dt.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's edits:
 * Message_BombersNotebookQueueEvent takes MM3D's extra argument (-1) and MM3D's ids, and
 * EnDt_TriggerMeetingNotebookEvent queues one more event (BOMBERS_NOTEBOOK_EVENT_42) between mm's two;
 * EnDt_TriggerMeetingRewardEvent clears the parent before it sets textIdIndex (mm sets textIdIndex first);
 * EnDt_FinishMeetingCutscene reads the current frame through FUN_004d19ec and the current message id through
 * MessageMgr_Get, and CutsceneManager_Queue takes MM3D's extra argument.
 * FUN_00442cb0 is mm's EnDt_TriggerFinalNightTalkEvent, which FUN_00442db4 sets as mm does; it queues the mayor's
 * notebook entry before FUN_004d1c88, mm's EnDt_SetupFinalNightState (0x442D60 to 0x442D7C).
 * EnDt_SetupRegularState does not queue mm's notebook event for the mayor (0x30B424 to 0x30B438); FUN_0056b25c there is
 * mm's EnDt_OfferRegularTalk. EnDt_UpdateCutsceneFocusTarget is static (mm's is not); MM3D inlines it. */
#include "game/actors/En_Dt/z_en_dt.h"
#include "game/actors/En_Muto/z_en_muto.h"
#include "game/actors/En_Baisen/z_en_baisen.h"

extern "C" {

typedef enum {
    /* 0 */ EN_DT_CS_STATE_NONE,
    /* 1 */ EN_DT_CS_STATE_WAITING,
    /* 2 */ EN_DT_CS_STATE_PLAYING
} EnDtCutsceneState;

typedef enum {
    /* 0 */ EN_DT_CS_FOCUS_TARGET_MUTO,
    /* 1 */ EN_DT_CS_FOCUS_TARGET_BAISEN,
    /* 2 */ EN_DT_CS_FOCUS_TARGET_MAYOR
} EnDtCutsceneFocusTarget;

typedef enum {
    /* 0 */ EN_DT_APPEARANCE_DEFAULT,
    /* 1 */ EN_DT_APPEARANCE_PRE_MEETING,
    /* 2 */ EN_DT_APPEARANCE_POST_MEETING,
    /* 3 */ EN_DT_APPEARANCE_UNUSED,
    /* 4 */ EN_DT_APPEARANCE_RESOLUTION_TALK,
    /* 5 */ EN_DT_APPEARANCE_RESOLVED_MEETING,
    /* 6 */ EN_DT_APPEARANCE_MAX
} EnDtAppearance;

static u16 sTextIds[] = {
    0x2ABD, 0x2ABE, 0x2ABF, 0x2AC0, 0x2ABE, 0x2AC1, 0x2AC2, 0x2AC3, 0x2AC4, 0x2ABB, 0x2ABC, 0x2AC6, 0x2AC7, 0x2AC8,
    0x2AC9, 0x2ACA, 0x2ACB, 0x2ACC, 0x2ACD, 0x2ACE, 0x2ACF, 0x2AD0, 0x2AD1, 0x2AC5, 0x2AD3, 0x2AD4, 0x2AD2,
};

static s32 sCutsceneFocusTargetTable[] = {
    EN_DT_CS_FOCUS_TARGET_BAISEN, EN_DT_CS_FOCUS_TARGET_MAYOR,  EN_DT_CS_FOCUS_TARGET_MUTO,
    EN_DT_CS_FOCUS_TARGET_MUTO,   EN_DT_CS_FOCUS_TARGET_MAYOR,  EN_DT_CS_FOCUS_TARGET_BAISEN,
    EN_DT_CS_FOCUS_TARGET_MAYOR,  EN_DT_CS_FOCUS_TARGET_MUTO,   EN_DT_CS_FOCUS_TARGET_MAYOR,
    EN_DT_CS_FOCUS_TARGET_BAISEN, EN_DT_CS_FOCUS_TARGET_MUTO,   EN_DT_CS_FOCUS_TARGET_BAISEN,
    EN_DT_CS_FOCUS_TARGET_MAYOR,  EN_DT_CS_FOCUS_TARGET_MUTO,   EN_DT_CS_FOCUS_TARGET_MAYOR,
    EN_DT_CS_FOCUS_TARGET_MUTO,   EN_DT_CS_FOCUS_TARGET_BAISEN, EN_DT_CS_FOCUS_TARGET_MAYOR,
    EN_DT_CS_FOCUS_TARGET_BAISEN, EN_DT_CS_FOCUS_TARGET_MAYOR,  EN_DT_CS_FOCUS_TARGET_MUTO,
    EN_DT_CS_FOCUS_TARGET_MAYOR,  EN_DT_CS_FOCUS_TARGET_MAYOR,  EN_DT_CS_FOCUS_TARGET_MAYOR,
};

static s16 sStringIdCsIndexTable[] = {
    0x2ABB, 0, 0x2ABD, 0, 0x2AC0, 1, 0x2AC1, 2, 0x2AC4, 3, 0x2AC6, 4,
    0x2AC7, 5, 0x2AC8, 6, 0x2AC9, 7, 0x2ACC, 8, 0x2ACF, 9, 0x2AD0, 10,
};

static void EnDt_UpdateCutsceneFocusTarget(EnDt* self) {
    if ((self->npcEnMuto != NULL) && (self->npcEnBaisen != NULL)) {
        EnMuto* npcEnMuto = (EnMuto*)self->npcEnMuto;
        EnBaisen* npcEnBaisen = (EnBaisen*)self->npcEnBaisen;

        switch (sCutsceneFocusTargetTable[self->textIdIndex]) {
            case EN_DT_CS_FOCUS_TARGET_MUTO:
                npcEnMuto->targetActor = self->npcEnMuto;
                npcEnBaisen->targetActor = self->npcEnMuto;
                self->targetActor = self->npcEnMuto;
                break;

            case EN_DT_CS_FOCUS_TARGET_BAISEN:
                npcEnMuto->targetActor = self->npcEnBaisen;
                npcEnBaisen->targetActor = self->npcEnBaisen;
                self->targetActor = self->npcEnBaisen;
                break;

            case EN_DT_CS_FOCUS_TARGET_MAYOR:
                npcEnMuto->targetActor = &self->actor;
                npcEnBaisen->targetActor = &self->actor;
                self->targetActor = &self->actor;
                break;

            default:
                break;
        }
    }
}

void EnDt_SetupRegularState(EnDt* self, PlayState* play) {
    self->textIdIndex = 0;

    if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_MAYOR_HEART_PIECE)) {
        if (CHECK_WEEKEVENTREG(WEEKEVENTREG_RESOLVED_MAYOR_MEETING)) {
            self->textIdIndex = 21;
            self->appearancePhase = EN_DT_APPEARANCE_RESOLVED_MEETING;
            EnDt_UpdateAppearance(self);

            self->actor.textId = sTextIds[self->textIdIndex];
            Message_StartTextbox(play, self->actor.textId, &self->actor);
            Player_SetCsActionWithHaltedActors(play, &self->actor, PLAYER_CSACTION_WAIT);

            self->state = EN_DT_NPC_STATE_IDLE;
            self->actionFunc = EnDt_UpdateMeetingCutscene;
            return;
        }
    } else if (CHECK_WEEKEVENTREG(WEEKEVENTREG_RESOLVED_MAYOR_MEETING)) {
        self->textIdIndex = 23;
        self->appearancePhase = EN_DT_APPEARANCE_RESOLVED_MEETING;
        self->meetingFinished = true;
        EnDt_UpdateAppearance(self);
    }

    if (self->appearancePhase == EN_DT_APPEARANCE_DEFAULT) {
        if (CHECK_WEEKEVENTREG(WEEKEVENTREG_ATTENDED_MAYOR_MEETING)) {
            self->textIdIndex = 9;
            self->appearancePhase = EN_DT_APPEARANCE_POST_MEETING;
        }

        EnDt_UpdateAppearance(self);
        if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_ATTENDED_MAYOR_MEETING)) {
            self->appearancePhase = EN_DT_APPEARANCE_PRE_MEETING;
        }
    }

    self->actor.textId = sTextIds[self->textIdIndex];
    if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_RESOLVED_MAYOR_MEETING)) {
        EnDt_UpdateCutsceneFocusTarget(self);
    }

    self->state = EN_DT_NPC_STATE_IDLE;
    self->actionFunc = FUN_0056b25c;
}

#ifdef NON_MATCHING
// 6 words off: in the loop over sStringIdCsIndexTable the game loads the table's entry into r1 before the message
// id into r0, where this loads the id into r1 after the entry into r0; the same compare either way.
void EnDt_FinishMeetingCutscene(EnDt* self, PlayState* play) {
    f32 curFrame = FUN_004d19ec(&self->skelAnime);

    if (self->timer != 0) {
        if (self->timer == 1) {
            if ((self->textIdIndex == 8) || (self->appearancePhase == EN_DT_APPEARANCE_RESOLUTION_TALK)) {
                EnDt_UpdateAppearance(self);
            }

            self->appearancePhase++;
            if (self->appearancePhase >= EN_DT_APPEARANCE_MAX) {
                self->appearancePhase = EN_DT_APPEARANCE_RESOLVED_MEETING;
            }
        }
    } else if (curFrame >= self->animEndFrame) {
        Camera* subCam;
        s32 index;
        s32 csIdIndex = sStringIdCsIndexTable[self->csIdIndex + 1];

        EnDt_UpdateAppearance(self);

        Message_CloseTextbox(play);
        self->actor.textId = sTextIds[self->textIdIndex];
        Message_StartTextbox(play, self->actor.textId, &self->actor);

        if (self->textIdIndex == 8) {
            Message_BombersNotebookQueueEvent(play, BOMBERS_NOTEBOOK_PERSON_MAYOR_DOTOUR, -1);
        }

        for (index = 0; index < ARRAY_COUNT(sStringIdCsIndexTable); index++) {
            if ((Message_GetCurrentTextId() == sStringIdCsIndexTable[index]) ||
                (self->actor.textId == sStringIdCsIndexTable[index])) {
                self->csIdIndex = index;
            }
        }

        index = sStringIdCsIndexTable[self->csIdIndex + 1];
        if ((self->cutsceneState == EN_DT_CS_STATE_PLAYING) && (index != csIdIndex)) {
            self->cutsceneState = EN_DT_CS_STATE_WAITING;
            CutsceneManager_Stop(self->csIds[csIdIndex]);
            CutsceneManager_Queue(self->csIds[index], 1);
        }

        EnDt_UpdateCutsceneFocusTarget(self);
        Actor_ChangeFocus(&self->actor, play, self->targetActor);

        subCam = Play_GetCamera(play, CutsceneManager_GetCurrentSubCamId(self->csIds[index]));
        Camera_SetTargetActor(subCam, self->targetActor);

        self->actionFunc = EnDt_UpdateMeetingCutscene;
    }
}
#endif

void EnDt_TriggerMeetingRewardEvent(EnDt* self, PlayState* play) {
    if (Actor_HasParent(&self->actor, play)) {
        self->actor.parent = NULL;
        self->textIdIndex = 22;
        self->actor.textId = sTextIds[self->textIdIndex];

        Actor_OfferTalkExchange(&self->actor, play, 400.0f, 400.0f, PLAYER_IA_MINUS1);

        SET_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_MAYOR_HEART_PIECE);
        self->actionFunc = EnDt_TriggerMeetingNotebookEvent;
    } else {
        Actor_OfferGetItem(&self->actor, play, GI_HEART_PIECE, 300.0f, 300.0f);
    }
}

void EnDt_TriggerMeetingNotebookEvent(EnDt* self, PlayState* play) {
    SkelAnime_Update(&self->skelAnime);

    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        Message_BombersNotebookQueueEvent(play, BOMBERS_NOTEBOOK_EVENT_RECEIVED_MAYOR_HP, -1);
        Message_BombersNotebookQueueEvent(play, BOMBERS_NOTEBOOK_EVENT_42, -1);
        Message_BombersNotebookQueueEvent(play, BOMBERS_NOTEBOOK_PERSON_MAYOR_DOTOUR, -1);
        self->actionFunc = EnDt_UpdateMeetingCutscene;
    } else {
        Actor_OfferTalkExchange(&self->actor, play, 400.0f, 400.0f, PLAYER_IA_MINUS1);
    }
}

static void EnDt_UpdateHeadRotate(EnDt* self) {
    s32 yaw = ABS_ALT(BINANG_SUB(self->actor.yawTowardsPlayer, self->actor.world.rot.y));

    self->headRotTarget.y = 0;
    if (yaw < 0x4E20) {
        self->headRotTarget.y = BINANG_SUB(self->actor.yawTowardsPlayer, self->actor.world.rot.y);

        if (self->headRotTarget.y > 0x2710) {
            self->headRotTarget.y = 0x2710;
        } else if (self->headRotTarget.y < -0x2710) {
            self->headRotTarget.y = -0x2710;
        }
    }
}

void FUN_00442cb0(EnDt* self, PlayState* play) {
    EnDt_UpdateHeadRotate(self);

    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        Message_CloseTextbox(play);
        if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_TALKED_MAYOR_NIGHT_3)) {
            self->textIdIndex = 25;
            Message_ContinueTextbox(play, sTextIds[self->textIdIndex]);
            SET_WEEKEVENTREG(WEEKEVENTREG_TALKED_MAYOR_NIGHT_3);
        } else {
            Message_BombersNotebookQueueEvent(play, BOMBERS_NOTEBOOK_PERSON_MAYOR_DOTOUR, -1);
            FUN_004d1c88(self, play);
        }
    }
}
}
