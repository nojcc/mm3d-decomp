/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Ma_Yto/z_en_ma_yto.c:
 * EnMaYto_DinnerStartDialogue, which calls EnMaYto_HasSpokenToPlayer out of line, where armcc would inline it in
 * z_en_ma_yto.cpp. Body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: days 2 and 3
 * queue BOMBERS_NOTEBOOK_EVENT_MET_CREMIA on the first talk too, where mm queues it only once Cremia has spoken to
 * Link, and Message_BombersNotebookQueueEvent takes MM3D's third argument, -1.
 * EnMaYto_BarnStartDialogue, which also calls EnMaYto_HasSpokenToPlayer out of line, and EnMaYto_SetFaceExpression
 * (static: MM3D inlines it), and EnMaYto_InitFaceExpression (NON_MATCHING), which EnMaYto_SetupDinnerWait calls out of
 * line. MM3D's in EnMaYto_BarnStartDialogue: where the aliens were not fought off, it has a case
 * for each of days 2 and 3 (a switch; mm's one branch for every day), with texts 0x33A6 / 0x33A5 on day 2 and
 * 0x33A8 / 0x33A7 on day 3 (mm's 0x33B3 / 0x33B1), sets the face after the textbox on day 2's first talk, and
 * queues BOMBERS_NOTEBOOK_EVENT_MET_CREMIA on the first talk too, with MM3D's third argument, -1.
 * EnMaYto_TryFindRomani (NON_MATCHING), which z_en_ma_yto.cpp calls out of line, inlines EnMaYto_SearchRomani (static).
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

#ifdef NON_MATCHING
// 11 words off: in the first branch the game builds the zero in r2 and passes it on as is (r1 copied from it); armcc
// builds it in ip and copies it to both r1 and r2.
static void EnMaYto_SetRomaniFaceExpression(EnMaYto* self, s16 overrideEyeTexIndex, s16 mouthTexIndex) {
    EnMaYts* romani = (EnMaYts*)self->actor.child;

    if ((romani != NULL) && (romani->actor.id == ACTOR_EN_MA_YTS)) {
        romani->overrideEyeTexIndex = overrideEyeTexIndex;
        romani->mouthTexIndex = mouthTexIndex;
    }
}

void EnMaYto_InitFaceExpression(EnMaYto* self) {
    if ((CURRENT_DAY == 1) || CHECK_WEEKEVENTREG(WEEKEVENTREG_DEFENDED_AGAINST_ALIENS)) {
        EnMaYto_SetFaceExpression(self, 0, 1);
        EnMaYto_SetRomaniFaceExpression(self, 0, 0);
    } else {
        EnMaYto_SetFaceExpression(self, 5, 2);
        EnMaYto_SetRomaniFaceExpression(self, 1, 2);
    }
}
#endif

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

#ifdef NON_MATCHING
// EnMaYto_TryFindRomani: registers. The game adds 0x2000 to play in r1 for the NPC list and reads weekEventReg into r3;
// armcc swaps the two, and its first inlined search loop swaps r4 and ip. Without the search's redundant `continue`,
// only the first swap is left.
static s32 EnMaYto_SearchRomani(EnMaYto* self, PlayState* play) {
    Actor* npcActor = play->actorCtx.actorLists[ACTORCAT_NPC].head;

    while (npcActor != NULL) {
        if (npcActor->id == ACTOR_EN_MA_YTS) {
            EnMaYts* romani = (EnMaYts*)npcActor;
            s16 romaniType = EN_MA_YTS_GET_TYPE(&romani->actor);

            if (((self->type == MA_YTO_TYPE_DINNER) && (romaniType == MA_YTS_TYPE_SITTING)) ||
                ((self->type == MA_YTO_TYPE_BARN) && (romaniType == MA_YTS_TYPE_BARN))) {
                self->actor.child = &romani->actor;
                romani->actor.parent = &self->actor;
                return true;
            }

            npcActor = npcActor->next;
            continue;
        }
        npcActor = npcActor->next;
    }

    return false;
}

s32 EnMaYto_TryFindRomani(EnMaYto* self, PlayState* play) {
    switch (self->type) {
        case MA_YTO_TYPE_DEFAULT:
            return 0;

        case MA_YTO_TYPE_DINNER:
            if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_DEFENDED_AGAINST_ALIENS) && (CURRENT_DAY == 2)) {
                return 0;
            }
            if (EnMaYto_SearchRomani(self, play)) {
                return 2;
            }
            return 1;

        case MA_YTO_TYPE_BARN:
            if (CHECK_WEEKEVENTREG(WEEKEVENTREG_DEFENDED_AGAINST_ALIENS)) {
                if (EnMaYto_SearchRomani(self, play)) {
                    return 2;
                }
                return 1;
            }
            return 0;

        case MA_YTO_TYPE_AFTERMILKRUN:
            return 0;

        case MA_YTO_TYPE_4:
            return 0;

        default:
            return 0;
    }
}
#endif
}
