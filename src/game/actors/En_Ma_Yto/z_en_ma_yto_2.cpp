/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Ma_Yto/z_en_ma_yto.c:
 * EnMaYto_DinnerStartDialogue, which calls EnMaYto_HasSpokenToPlayer out of line, where armcc would inline it in
 * z_en_ma_yto.cpp. Body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: days 2 and 3
 * queue BOMBERS_NOTEBOOK_EVENT_MET_CREMIA on the first talk too, where mm queues it only once Cremia has spoken to
 * Link, and Message_BombersNotebookQueueEvent takes MM3D's third argument, -1.
 * EnMaYto_BarnStartDialogue, which also calls EnMaYto_HasSpokenToPlayer out of line, and EnMaYto_SetFaceExpression
 * (static: MM3D inlines it). MM3D's in EnMaYto_BarnStartDialogue: where the aliens were not fought off, it has a case
 * for each of days 2 and 3 (a switch; mm's one branch for every day), with texts 0x33A6 / 0x33A5 on day 2 and
 * 0x33A8 / 0x33A7 on day 3 (mm's 0x33B3 / 0x33B1), sets the face after the textbox on day 2's first talk, and
 * queues BOMBERS_NOTEBOOK_EVENT_MET_CREMIA on the first talk too, with MM3D's third argument, -1.
 */
#include "game/actors/En_Ma_Yto/z_en_ma_yto.h"

extern "C" {

void EnMaYto_DinnerStartDialogue(EnMaYto* self, PlayState* play) {
    switch (CURRENT_DAY) {
        case 1:
            if ((Player_GetMask(play) != PLAYER_MASK_NONE) && (GET_PLAYER_FORM == PLAYER_FORM_HUMAN)) {
                switch (Player_GetMask(play)) {
                    case PLAYER_MASK_ROMANI:
                        Message_StartTextbox(play, 0x235D, &self->actor);
                        self->textId = 0x235D;
                        break;

                    case PLAYER_MASK_CIRCUS_LEADER:
                        Message_StartTextbox(play, 0x235E, &self->actor);
                        self->textId = 0x235E;
                        break;

                    case PLAYER_MASK_KAFEIS_MASK:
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
                    Message_StartTextbox(play, 0x339F, &self->actor);
                    self->textId = 0x339F;
                } else {
                    EnMaYto_SetTalkedFlag();
                    Message_StartTextbox(play, 0x3397, &self->actor);
                    self->textId = 0x3397;
                }
            }
            break;

        case 2:
            if (EnMaYto_HasSpokenToPlayer()) {
                Message_StartTextbox(play, 0x33A6, &self->actor);
                self->textId = 0x33A6;
                Message_BombersNotebookQueueEvent(play, BOMBERS_NOTEBOOK_EVENT_MET_CREMIA, -1);
            } else {
                EnMaYto_SetTalkedFlag();
                Message_StartTextbox(play, 0x33A5, &self->actor);
                self->textId = 0x33A5;
                Message_BombersNotebookQueueEvent(play, BOMBERS_NOTEBOOK_EVENT_MET_CREMIA, -1);
            }
            break;

        case 3:
            if (EnMaYto_HasSpokenToPlayer()) {
                Message_StartTextbox(play, 0x33A8, &self->actor);
                self->textId = 0x33A8;
                Message_BombersNotebookQueueEvent(play, BOMBERS_NOTEBOOK_EVENT_MET_CREMIA, -1);
            } else {
                EnMaYto_SetTalkedFlag();
                Message_StartTextbox(play, 0x33A7, &self->actor);
                self->textId = 0x33A7;
                Message_BombersNotebookQueueEvent(play, BOMBERS_NOTEBOOK_EVENT_MET_CREMIA, -1);
            }
            break;

        default:
            break;
    }
}

static void EnMaYto_SetFaceExpression(EnMaYto* self, s16 overrideEyeTexIndex, s16 mouthIndex) {
    self->overrideEyeTexIndex = overrideEyeTexIndex;
    self->mouthTexIndex = mouthIndex;
}

void EnMaYto_BarnStartDialogue(EnMaYto* self, PlayState* play) {
    if (CHECK_WEEKEVENTREG(WEEKEVENTREG_DEFENDED_AGAINST_ALIENS)) {
        if (CURRENT_DAY == 2) {
            if (self->unk310 == 1) {
                Message_StartTextbox(play, 0x33AE, &self->actor);
                self->textId = 0x33AE;
            } else {
                self->unk310 = 1;
                EnMaYto_SetTalkedFlag();
                Message_StartTextbox(play, 0x33A9, &self->actor);
                self->textId = 0x33A9;
            }
        } else if (CURRENT_DAY == 3) {
            if (self->unk310 == 1) {
                Message_StartTextbox(play, 0x33CB, &self->actor);
                self->textId = 0x33CB;
            } else {
                self->unk310 = 1;
                EnMaYto_SetTalkedFlag();
                EnMaYto_SetFaceExpression(self, 0, 1);
                Message_StartTextbox(play, 0x33C6, &self->actor);
                self->textId = 0x33C6;
            }
        }
    } else {
        switch (CURRENT_DAY) {
            case 2:
                if (EnMaYto_HasSpokenToPlayer()) {
                    self->unk31E = 2;
                    EnMaYto_SetFaceExpression(self, 5, 3);
                    Message_StartTextbox(play, 0x33A6, &self->actor);
                    self->textId = 0x33A6;
                    Message_BombersNotebookQueueEvent(play, BOMBERS_NOTEBOOK_EVENT_MET_CREMIA, -1);
                } else {
                    EnMaYto_SetTalkedFlag();
                    Message_StartTextbox(play, 0x33A5, &self->actor);
                    self->textId = 0x33A5;
                    EnMaYto_SetFaceExpression(self, 5, 3);
                    Message_BombersNotebookQueueEvent(play, BOMBERS_NOTEBOOK_EVENT_MET_CREMIA, -1);
                }
                break;

            case 3:
                if (EnMaYto_HasSpokenToPlayer()) {
                    self->unk31E = 2;
                    EnMaYto_SetFaceExpression(self, 5, 3);
                    Message_StartTextbox(play, 0x33A8, &self->actor);
                    self->textId = 0x33A8;
                    Message_BombersNotebookQueueEvent(play, BOMBERS_NOTEBOOK_EVENT_MET_CREMIA, -1);
                } else {
                    EnMaYto_SetTalkedFlag();
                    EnMaYto_SetFaceExpression(self, 5, 3);
                    Message_StartTextbox(play, 0x33A7, &self->actor);
                    self->textId = 0x33A7;
                    Message_BombersNotebookQueueEvent(play, BOMBERS_NOTEBOOK_EVENT_MET_CREMIA, -1);
                }
                break;

            default:
                break;
        }
    }
}
}
