/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Ma_Yto/z_en_ma_yto.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d, and the FALLTHROUGH
 * attribute macro, which is a comment here. EnMaYto_SetupDinnerWait: ACTOR_EN_MA_YTS is MM3D's id, and
 * func_80B90E50 is static (MM3D inlines it). EnMaYto_Update (NON_MATCHING) inlines EnMaYto_UpdateCollision,
 * func_80B90C78 and EnMaYto_UpdateEyes; MM3D blinks at 150 (mm 100), writes func_80B90C78's tracking choice as an
 * if/else around the unk31E tests, and copies the player's position to trackPos through core registers.
 * EnMaYto_WarmFuzzyFeelingCs (NON_MATCHING) adds a cue 10 that changes to CREMIA_ANIM_24, keeps mm's file-level sCueId
 * as the global sEnMaYtoCueId, and checks the last frame with FUN_0022dc60 (mm's Animation_OnFrame).
 * EnMaYto_PostMilkRunGiveReward reads the inventory through func_001F3D5C (mm's INV_CONTENT);
 * EnMaYto_AfterMilkRunDialogueHandler inlines it with EnMaYto_AfterMilkRunChooseNextDialogue and the setup functions,
 * which are static. CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section
 * 6). */
#include "game/actors/En_Ma_Yto/z_en_ma_yto.h"

extern "C" {

void EnMaYto_KeepLookingForRomani(EnMaYto* self, PlayState* play) {
    if (EnMaYto_TryFindRomani(self, play) == 2) {
        EnMaYto_ChooseAction(self, play);
    }
}

s32 EnMaYto_HasSpokenToPlayer(void) {
    switch (CURRENT_DAY) {
        case 3:
            if (CHECK_WEEKEVENTREG(WEEKEVENTREG_13_10)) {
                return true;
            }
            // fallthrough
        case 2:
            if (CHECK_WEEKEVENTREG(WEEKEVENTREG_13_08)) {
                return true;
            }
            // fallthrough
        case 1:
            if (CHECK_WEEKEVENTREG(WEEKEVENTREG_13_04)) {
                return true;
            }
            break;

        default:
            break;
    }
    return false;
}

static void EnMaYto_SetFaceExpression(EnMaYto* self, s16 overrideEyeTexIndex, s16 mouthIndex) {
    self->overrideEyeTexIndex = overrideEyeTexIndex;
    self->mouthTexIndex = mouthIndex;
}

static void EnMaYto_SetupPostMilkRunWaitDialogueEnd(EnMaYto* self) {
    self->actionFunc = EnMaYto_PostMilkRunWaitDialogueEnd;
}

static void EnMaYto_SetupAfterMilkRunDialogueHandler(EnMaYto* self) {
    self->actionFunc = EnMaYto_AfterMilkRunDialogueHandler;
}

static void EnMaYto_SetupPostMilkRunExplainReward(EnMaYto* self) {
    self->actionFunc = EnMaYto_PostMilkRunExplainReward;
}

void EnMaYto_PostMilkRunGiveReward(EnMaYto* self, PlayState* play) {
    if (Actor_HasParent(&self->actor, play)) {
        EnMaYto_SetupPostMilkRunExplainReward(self);
    } else if (func_001F3D5C(ITEM_MASK_ROMANI) == ITEM_MASK_ROMANI) {
        Actor_OfferGetItem(&self->actor, play, GI_RUPEE_HUGE, 500.0f, 100.0f);
        self->unk310 = 2;
    } else {
        Actor_OfferGetItem(&self->actor, play, GI_MASK_ROMANI, 500.0f, 100.0f);
        self->unk310 = 1;
    }
}

static void EnMaYto_SetupPostMilkRunGiveReward(EnMaYto* self) {
    self->actionFunc = EnMaYto_PostMilkRunGiveReward;
}

static void EnMaYto_AfterMilkRunChooseNextDialogue(EnMaYto* self, PlayState* play) {
    if (Message_ShouldAdvance(play)) {
        switch (self->textId) {
            case 0x33C1:
                EnMaYto_SetFaceExpression(self, 3, 1);
                Message_StartTextbox(play, 0x33C2, &self->actor);
                self->textId = 0x33C2;
                break;

            case 0x33C2:
                Message_CloseTextbox(play);
                EnMaYto_SetupPostMilkRunGiveReward(self);
                EnMaYto_PostMilkRunGiveReward(self, play);
                break;

            default:
                break;
        }
    }
}

void EnMaYto_AfterMilkRunDialogueHandler(EnMaYto* self, PlayState* play) {
    switch (Message_GetState(&play->msgCtx)) {
        case TEXT_STATE_NONE:
        case TEXT_STATE_NEXT:
        case TEXT_STATE_CLOSING:
        case TEXT_STATE_FADING:
        case TEXT_STATE_CHOICE:
        case TEXT_STATE_DONE:
            break;

        case TEXT_STATE_EVENT:
            EnMaYto_AfterMilkRunChooseNextDialogue(self, play);
            break;

        default:
            break;
    }

    Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 5, 0x71C, 0xB6);
}

// MM3D queues a notebook event of its own, 0x112 with the text 0x33C0, before the failed run's textbox.
void EnMaYto_AfterMilkRunInit(EnMaYto* self, PlayState* play) {
    self->actor.flags |= ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;

    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->actor.flags &= ~ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;

        if (CHECK_WEEKEVENTREG(WEEKEVENTREG_ESCORTED_CREMIA)) {
            Message_StartTextbox(play, 0x33C1, &self->actor);
            self->textId = 0x33C1;
        } else {
            // Failed milk minigame
            EnMaYto_SetFaceExpression(self, 5, 2);
            Message_BombersNotebookQueueEvent(play, 0x112, 0x33C0);
            Message_StartTextbox(play, 0x33C0, &self->actor);
            self->textId = 0x33C0;
            SET_WEEKEVENTREG(WEEKEVENTREG_14_01);
            self->unk310 = 4;
            EnMaYto_SetupPostMilkRunWaitDialogueEnd(self);
            Message_BombersNotebookQueueEvent(play, BOMBERS_NOTEBOOK_EVENT_MET_CREMIA, -1);
            return;
        }

        EnMaYto_SetupAfterMilkRunDialogueHandler(self);
    } else {
        Actor_OfferTalk(&self->actor, play, 200.0f);
    }
}

static void func_80B90E50(EnMaYto* self, s16 arg1) {
    EnMaYts* romani = (EnMaYts*)self->actor.child;

    if ((romani != NULL) && (romani->actor.id == ACTOR_EN_MA_YTS)) {
        romani->unk_F2E = arg1;
    }
}

void EnMaYto_SetupDinnerWait(EnMaYto* self) {
    if ((CURRENT_DAY == 1) || CHECK_WEEKEVENTREG(WEEKEVENTREG_DEFENDED_AGAINST_ALIENS)) {
        func_80B90E50(self, 0);
        self->unk31E = 0;
    } else {
        func_80B90E50(self, 2);
        self->unk31E = 2;
    }

    EnMaYto_InitFaceExpression(self);
    self->actionFunc = EnMaYto_DinnerWait;
}

#ifdef NON_MATCHING
// 8 words off: the game copies self into r6 before play into r5 in the prologue, and stores trackPos.y and .z through
// self where armcc goes through self + 0x400 (this held in a second register for the inlined func_80B90C78).
static void EnMaYto_UpdateCollision(EnMaYto* self, PlayState* play) {
    if (self->actionFunc != EnMaYto_WarmFuzzyFeelingCs) {
        Collider_UpdateCylinder(&self->actor, &self->collider);
        FUN_002130a4(play, &play->colChkCtx, &self->collider.base);
    }
}

static void EnMaYto_UpdateEyes(EnMaYto* self) {
    if (self->overrideEyeTexIndex != 0) {
        self->eyeTexIndex = self->overrideEyeTexIndex;
    } else if (self->blinkTimer == 150) {
        if (self->eyeTexIndex == 0) {
            self->blinkTimer = 0;
        } else {
            self->eyeTexIndex--;
        }
    } else {
        self->blinkTimer++;
        if (self->blinkTimer == 150) {
            self->eyeTexIndex = 2;
        }
    }
}

static void func_80B90C78(EnMaYto* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    s16 trackingMode;

    FUN_004cfab0(&self->skelAnime);
    if (self->unk31E == 2) {
        trackingMode = NPC_TRACKING_NONE;
    } else {
        trackingMode = NPC_TRACKING_PLAYER_AUTO_TURN;
        if (self->unk31E == 0) {
            CopyF32(&self->interactInfo.trackPos.x, &player->actor.world.pos.x);
            CopyF32(&self->interactInfo.trackPos.y, &player->actor.world.pos.y);
            CopyF32(&self->interactInfo.trackPos.z, &player->actor.world.pos.z);
            self->interactInfo.yOffset = 0.0f;
        } else if (self->unk31E == 1) {
            Math_Vec3f_StepTo(&self->interactInfo.trackPos, &self->actor.child->world.pos, 8.0f);
            self->interactInfo.yOffset = 0.0f;
        }
    }

    if (self->unk320 == 0) {
        if (self->actionFunc == EnMaYto_WarmFuzzyFeelingCs) {
            self->interactInfo.headRot.y = 0;
            self->interactInfo.headRot.x = 0;
        } else {
            FUN_0054abf8(&self->actor, &self->interactInfo, 13, trackingMode);
        }
    } else {
        Math_SmoothStepToS(&self->interactInfo.headRot.y, 0, 3, 0x71C, 0xB6);
        Math_SmoothStepToS(&self->interactInfo.headRot.x, 0x18E3, 5, 0x71C, 0xB6);
    }

    EnMaYto_UpdateEyes(self);
}

void EnMaYto_Update(Actor* thisx, PlayState* play) {
    EnMaYto* self = (EnMaYto*)thisx;

    self->actionFunc(self, play);
    EnMaYto_UpdateCollision(self, play);
    func_80B90C78(self, play);
}
#endif

#ifdef NON_MATCHING
// 26 words off: the game keeps sCueId's address in r5, play in r6 and cueChannel in r7 (armcc: r7, r5, r6), and
// reads endFrame through a base of &skelAnime.unk_3C.animation, branching where armcc uses ldreq/cmpeq.
void EnMaYto_WarmFuzzyFeelingCs(EnMaYto* self, PlayState* play) {
    if (Cutscene_IsCueInChannel(play, CS_CMD_ACTOR_CUE_556)) {
        s32 cueChannel = Cutscene_GetCueChannel(play, CS_CMD_ACTOR_CUE_556);

        if (play->csCtx.curFrame == play->csCtx.actorCues[cueChannel]->startFrame) {
            u16 cueId = play->csCtx.actorCues[cueChannel]->id;

            if (cueId != sEnMaYtoCueId) {
                sEnMaYtoCueId = cueId;
                switch (cueId) {
                    case 1:
                        EnMaYto_ChangeAnim(self, CREMIA_ANIM_0);
                        break;

                    case 2:
                        SET_WEEKEVENTREG(WEEKEVENTREG_14_01);
                        EnMaYto_ChangeAnim(self, CREMIA_ANIM_18);
                        break;

                    case 3:
                        EnMaYto_ChangeAnim(self, CREMIA_ANIM_22);
                        break;

                    case 10:
                        EnMaYto_ChangeAnim(self, CREMIA_ANIM_24);
                        break;

                    default:
                        break;
                }
            }
        }

        Cutscene_ActorTranslateAndYaw(&self->actor, play, cueChannel);
        if ((sEnMaYtoCueId == 2) && (self->skelAnime.unk_3C.animation == CREMIA_ANIM_HUG_START) &&
            FUN_0022dc60(&self->skelAnime, self->skelAnime.unk_3C.endFrame, 2.0f / 3)) {
            EnMaYto_ChangeAnim(self, CREMIA_ANIM_20);
        }
    } else {
        sEnMaYtoCueId = 99;
    }
}
#endif

void EnMaYto_SetupDefaultWait(EnMaYto* self) {
    if (self->actor.shape.rot.y == self->actor.home.rot.y) {
        self->animIndex = CREMIA_ANIM_11;
        EnMaYto_ChangeAnim(self, CREMIA_ANIM_11);
    } else {
        self->animIndex = CREMIA_ANIM_1;
        EnMaYto_ChangeAnim(self, CREMIA_ANIM_1);
    }

    EnMaYto_InitFaceExpression(self);
    self->unk31E = 2;
    self->actionFunc = EnMaYto_DefaultWait;
}

#ifdef NON_MATCHING
// The branches are laid out differently: the game stores day 3's flag in place and shares one store for days 1
// and 2, where armcc stores day 1's in place. With or without mm's empty default.
void EnMaYto_SetTalkedFlag(void) {
    switch (CURRENT_DAY) {
        case 1:
            SET_WEEKEVENTREG(WEEKEVENTREG_13_04);
            break;

        case 2:
            SET_WEEKEVENTREG(WEEKEVENTREG_13_08);
            break;

        case 3:
            SET_WEEKEVENTREG(WEEKEVENTREG_13_10);
            break;

        default:
            break;
    }
}
#endif
}
