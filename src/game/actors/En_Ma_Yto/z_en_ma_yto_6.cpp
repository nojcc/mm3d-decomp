/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Ma_Yto/z_en_ma_yto.c.
 * EnMaYto_DefaultWait. `this` is `self`. The helpers MM3D inlines here are static; EnMaYto_HasSpokenToPlayer and
 * EnMaYto_SetTalkedFlag, which it calls, are in z_en_ma_yto.cpp. MM3D's: Message_BombersNotebookQueueEvent takes a
 * third argument, -1 (0x4B9870, 0x4B98C4). FUN_0045b8f4 is where mm sets EnMaYto_DefaultDialogueHandler. */
#include "game/actors/En_Ma_Yto/z_en_ma_yto.h"

extern "C" {

static void EnMaYto_SetFaceExpression(EnMaYto* self, s16 overrideEyeTexIndex, s16 mouthIndex) {
    self->overrideEyeTexIndex = overrideEyeTexIndex;
    self->mouthTexIndex = mouthIndex;
}

static s32 EnMaYto_HasSpokenToPlayerToday(void) {
    switch (CURRENT_DAY) {
        case 1:
            if (CHECK_WEEKEVENTREG(WEEKEVENTREG_13_04)) {
                return true;
            }
            break;

        case 2:
            if (CHECK_WEEKEVENTREG(WEEKEVENTREG_13_08)) {
                return true;
            }
            break;

        case 3:
            if (CHECK_WEEKEVENTREG(WEEKEVENTREG_13_10)) {
                return true;
            }
            break;

        default:
            break;
    }
    return false;
}

static void EnMaYto_DefaultStartDialogue(EnMaYto* self, PlayState* play) {
    if (CURRENT_DAY == 1) {
        if ((Player_GetMask(play) != PLAYER_MASK_NONE) && (GET_PLAYER_FORM == PLAYER_FORM_HUMAN)) {
            switch (Player_GetMask(play)) {
                case PLAYER_MASK_ROMANI:
                    Message_StartTextbox(play, 0x235D, &self->actor);
                    self->textId = 0x235D;
                    break;

                case PLAYER_MASK_CIRCUS_LEADER:
                    EnMaYto_SetFaceExpression(self, 1, 3);
                    Message_StartTextbox(play, 0x235E, &self->actor);
                    self->textId = 0x235E;
                    break;

                case PLAYER_MASK_KAFEIS_MASK:
                    EnMaYto_SetFaceExpression(self, 1, 2);
                    Message_StartTextbox(play, 0x235F, &self->actor);
                    self->textId = 0x235F;
                    break;

                case PLAYER_MASK_COUPLE:
                    Message_StartTextbox(play, 0x2360, &self->actor);
                    self->textId = 0x2360;
                    break;

                default:
                    Message_StartTextbox(play, 0x2361, &self->actor);
                    self->textId = 0x2361;
                    break;
            }
        } else {
            if (EnMaYto_HasSpokenToPlayer()) {
                Message_StartTextbox(play, 0x3394, &self->actor);
                self->textId = 0x3394;
            } else {
                EnMaYto_SetTalkedFlag();
                Message_StartTextbox(play, 0x3390, &self->actor);
                self->textId = 0x3390;
            }
        }
    } else if (CURRENT_DAY == 3) {
        if (EnMaYto_HasSpokenToPlayerToday()) {
            EnMaYto_SetFaceExpression(self, 0, 3);
            Message_StartTextbox(play, 0x33C5, &self->actor);
            self->textId = 0x33C5;
            Message_BombersNotebookQueueEvent(play, BOMBERS_NOTEBOOK_EVENT_MET_CREMIA, -1);
        } else {
            EnMaYto_SetTalkedFlag();
            EnMaYto_SetFaceExpression(self, 0, 3);
            Message_StartTextbox(play, 0x33C4, &self->actor);
            self->textId = 0x33C4;
            Message_BombersNotebookQueueEvent(play, BOMBERS_NOTEBOOK_EVENT_MET_CREMIA, -1);
        }
    }
}

static void EnMaYto_SetupDefaultDialogueHandler(EnMaYto* self) {
    EnMaYto_ChangeAnim(self, CREMIA_ANIM_1);
    self->unk31E = 2;
    self->actionFunc = FUN_0045b8f4;
}

void EnMaYto_DefaultWait(EnMaYto* self, PlayState* play) {
    s16 rotY = self->actor.home.rot.y - 0x8000;
    s16 direction;

    direction = rotY - self->actor.yawTowardsPlayer;
    if (!Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.home.rot.y, 5, 0x3000, 0x100) &&
        (self->animIndex == CREMIA_ANIM_1)) {
        self->animIndex = CREMIA_ANIM_11;
        EnMaYto_ChangeAnim(self, CREMIA_ANIM_11);
    }

    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        EnMaYto_DefaultStartDialogue(self, play);
        EnMaYto_SetupDefaultDialogueHandler(self);
    } else if (ABS_ALT(direction) < 0x1555) {
        Actor_OfferTalk(&self->actor, play, 100.0f);
    }
}
}
