/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Ma_Yts/z_en_ma_yts.c. Function bodies unchanged but for `this`, which is `self` in C++ as
 * in zeldaret/oot3d, and MM3D's third argument (-1) of Message_BombersNotebookQueueEvent; MM3D inlines every call of
 * EnMaYts_SetFaceExpression and armlink removed it (symbols/removed.csv). EnMaYts_SetupDialogueHandler is static: MM3D
 * inlines it.
 * EnMaYts_ChooseNextDialogue is static: MM3D inlines it in EnMaYts_DialogueHandler.
 */
#include "game/actors/En_Ma_Yts/z_en_ma_yts.h"

extern "C" {

void EnMaYts_SetFaceExpression(EnMaYts* self, s16 overrideEyeTexIndex, s16 mouthTexIndex) {
    self->overrideEyeTexIndex = overrideEyeTexIndex;
    self->mouthTexIndex = mouthTexIndex;
    if (self->overrideEyeTexIndex == 0) {
        self->eyeTexIndex = 0;
    }
}

void EnMaYts_SetupStartDialogue(EnMaYts* self) {
    EnMaYts_SetFaceExpression(self, 0, 0);
    self->actionFunc = EnMaYts_StartDialogue;
}

static void EnMaYts_SetupDialogueHandler(EnMaYts* self) {
    self->actionFunc = EnMaYts_DialogueHandler;
}

void EnMaYts_StartDialogue(EnMaYts* self, PlayState* play) {
    s16 sp26 = self->actor.shape.rot.y - self->actor.yawTowardsPlayer;

    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        if (GET_PLAYER_FORM != PLAYER_FORM_HUMAN) {
            if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_65_80)) {
                // Saying to non-human Link: "Cremia went to town."
                SET_WEEKEVENTREG(WEEKEVENTREG_65_80);
                EnMaYts_SetFaceExpression(self, 0, 0);
                Message_StartTextbox(play, 0x335F, &self->actor);
                self->textId = 0x335F;
            } else {
                // Saying to non-human Link: "Pretend you did not hear that."
                EnMaYts_SetFaceExpression(self, 4, 3);
                Message_StartTextbox(play, 0x3362, &self->actor);
                self->textId = 0x3362;
                Message_BombersNotebookQueueEvent(play, BOMBERS_NOTEBOOK_EVENT_MET_ROMANI, -1);
            }
        } else if (Player_GetMask(play) != PLAYER_MASK_NONE) {
            if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_65_40)) {
                SET_WEEKEVENTREG(WEEKEVENTREG_65_40);
                EnMaYts_SetFaceExpression(self, 0, 0);
                Message_StartTextbox(play, 0x3363, &self->actor);
                self->textId = 0x3363;
            } else {
                EnMaYts_SetFaceExpression(self, 4, 2);
                Message_StartTextbox(play, 0x3366, &self->actor);
                self->textId = 0x3366;
                Message_BombersNotebookQueueEvent(play, BOMBERS_NOTEBOOK_EVENT_MET_ROMANI, -1);
            }
        } else if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_PROMISED_TO_HELP_WITH_ALIENS)) {
            EnMaYts_SetFaceExpression(self, 0, 0);
            Message_StartTextbox(play, 0x3367, &self->actor);
            self->textId = 0x3367;
        } else {
            if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_65_20)) {
                // Saying to Grasshopper: "Cremia went to town."
                SET_WEEKEVENTREG(WEEKEVENTREG_65_20);
                EnMaYts_SetFaceExpression(self, 4, 2);
                Message_StartTextbox(play, 0x3369, &self->actor);
                self->textId = 0x3369;
            } else {
                // Saying to Grasshopper: "You're our bodyguard."
                EnMaYts_SetFaceExpression(self, 0, 0);
                Message_StartTextbox(play, 0x336C, &self->actor);
                self->textId = 0x336C;
                Message_BombersNotebookQueueEvent(play, BOMBERS_NOTEBOOK_EVENT_MET_ROMANI, -1);
            }
        }
        EnMaYts_SetupDialogueHandler(self);
    } else if (ABS_ALT(sp26) < 0x4000) {
        Actor_OfferTalk(&self->actor, play, 120.0f);
    }
}

static void EnMaYts_ChooseNextDialogue(EnMaYts* self, PlayState* play) {
    if (Message_ShouldAdvance(play)) {
        switch (self->textId) {
            case 0x335F:
                EnMaYts_SetFaceExpression(self, 0, 2);
                Message_StartTextbox(play, 0x3360, &self->actor);
                self->textId = 0x3360;
                break;

            case 0x3360:
                EnMaYts_SetFaceExpression(self, 4, 3);
                Message_StartTextbox(play, 0x3361, &self->actor);
                self->textId = 0x3361;
                Message_BombersNotebookQueueEvent(play, BOMBERS_NOTEBOOK_EVENT_MET_ROMANI, -1);
                break;

            case 0x3363:
                EnMaYts_SetFaceExpression(self, 1, 1);
                Message_StartTextbox(play, 0x3364, &self->actor);
                self->textId = 0x3364;
                break;

            case 0x3364:
                EnMaYts_SetFaceExpression(self, 4, 2);
                Message_StartTextbox(play, 0x3365, &self->actor);
                self->textId = 0x3365;
                Message_BombersNotebookQueueEvent(play, BOMBERS_NOTEBOOK_EVENT_MET_ROMANI, -1);
                break;

            case 0x3367:
                EnMaYts_SetFaceExpression(self, 4, 3);
                Message_StartTextbox(play, 0x3368, &self->actor);
                self->textId = 0x3368;
                Message_BombersNotebookQueueEvent(play, BOMBERS_NOTEBOOK_EVENT_MET_ROMANI, -1);
                break;

            case 0x3369:
                EnMaYts_SetFaceExpression(self, 0, 0);
                Message_StartTextbox(play, 0x336A, &self->actor);
                self->textId = 0x336A;
                break;

            case 0x336A:
                EnMaYts_SetFaceExpression(self, 3, 3);
                Message_StartTextbox(play, 0x336B, &self->actor);
                self->textId = 0x336B;
                Message_BombersNotebookQueueEvent(play, BOMBERS_NOTEBOOK_EVENT_MET_ROMANI, -1);
                break;

            default:
                break;
        }
    }
}

void EnMaYts_DialogueHandler(EnMaYts* self, PlayState* play) {
    switch (Message_GetState(&play->msgCtx)) {
        case TEXT_STATE_EVENT:
            EnMaYts_ChooseNextDialogue(self, play);
            break;

        case TEXT_STATE_DONE:
            if (Message_ShouldAdvance(play)) {
                EnMaYts_SetupStartDialogue(self);
            }
            break;

        case TEXT_STATE_NONE:
        case TEXT_STATE_NEXT:
        case TEXT_STATE_CLOSING:
        case TEXT_STATE_FADING:
        case TEXT_STATE_CHOICE:
        default:
            break;
    }
}

#ifdef NON_MATCHING
// 2 words off: the game loads csCtx.curFrame into r3 and the cue's startFrame into r2; armcc swaps them (with the
// comparison written mm's way round, 12 off). MM3D compares both tests the other way round, plays animation 22 for
// cue 3 (mm: ENMATYS_ANIM_12), checks the end frame with FUN_004cfac0 and keeps the cue id as a u16.
void EnMaYts_EndCreditsHandler(EnMaYts* self, PlayState* play) {
    if (Cutscene_IsCueInChannel(play, CS_CMD_ACTOR_CUE_120)) {
        s32 cueChannel = Cutscene_GetCueChannel(play, CS_CMD_ACTOR_CUE_120);

        if (play->csCtx.actorCues[cueChannel]->startFrame == play->csCtx.curFrame) {
            if (play->csCtx.actorCues[cueChannel]->id != sEnMaYtsCueId) {
                sEnMaYtsCueId = play->csCtx.actorCues[cueChannel]->id;
                self->endCreditsFlag = 0;
                switch (play->csCtx.actorCues[cueChannel]->id) {
                    case 1:
                        self->hasBow = true;
                        EnMaYts_ChangeAnim(self, ENMATYS_ANIM_0);
                        break;

                    case 2:
                        self->hasBow = false;
                        EnMaYts_ChangeAnim(self, ENMATYS_ANIM_2);
                        break;

                    case 3:
                        self->hasBow = true;
                        EnMaYts_ChangeAnim(self, ENMATYS_ANIM_22);
                        break;

                    case 4:
                        self->hasBow = true;
                        EnMaYts_ChangeAnim(self, ENMATYS_ANIM_20);
                        break;

                    default:
                        break;
                }
            }
        }

        Cutscene_ActorTranslateAndYaw(&self->actor, play, cueChannel);
        if ((sEnMaYtsCueId == 2) && (self->endCreditsFlag == 0) &&
            FUN_004cfac0(&self->skelAnime, self->skelAnime.unk_3C.endFrame, 2.0f / 3)) {
            self->endCreditsFlag++;
            EnMaYts_ChangeAnim(self, ENMATYS_ANIM_5);
        }
    } else {
        sEnMaYtsCueId = 99;
        self->hasBow = true;
    }
}
#endif
}
