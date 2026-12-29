/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Mk/z_en_mk.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and mm's
 * play->msgCtx.currentTextId, which is Message_GetCurrentTextId() (include/z3Dmessage.h). func_80959624 is static:
 * MM3D inlines it into func_80959774. func_80959D28 turns the home yaw by 0x3415 (mm 0x4E20, scaled by 2/3).
 */
#include "game/actors/En_Mk/z_en_mk.h"

extern "C" {

static void func_80959624(EnMk* self, PlayState* play) {
    u16 textId;

    if (GET_PLAYER_FORM == PLAYER_FORM_ZORA) {
        if (self->unk_27A & 4) {
            textId = 0xFB9;
        } else if (CHECK_WEEKEVENTREG(WEEKEVENTREG_CLEARED_GREAT_BAY_TEMPLE)) {
            textId = 0xFBC;
        } else {
            textId = 0xFBB;
        }
    } else {
        textId = 0xFBA;
    }
    Message_StartTextbox(play, textId, &self->actor);
}

#ifdef NON_MATCHING
// 2 words off: the game copies shape.rot.y to world.rot.y through r1, armcc through r0. The text ids are a switch
// because the game tests them as textId - 0xFB9 against 0, 2 and 3 (mm's three compares give three getter calls).
void func_809596A0(EnMk* self, PlayState* play) {
    SkelAnime_Update(&self->skelAnime);

    switch (Message_GetCurrentTextId()) {
        case 0xFB9:
        case 0xFBB:
        case 0xFBC:
            Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 3, 0x400, 0x80);
            self->actor.world.rot.y = self->actor.shape.rot.y;
            break;
    }

    switch (Message_GetState(&play->msgCtx)) {
        case TEXT_STATE_EVENT:
            if (Message_ShouldAdvance(play)) {
                Message_CloseTextbox(play);
                self->actionFunc = func_80959774;
            }
            break;

        case TEXT_STATE_CLOSING:
            self->actionFunc = func_80959774;
            break;
    }
}
#endif

void func_80959774(EnMk* self, PlayState* play) {
    SkelAnime_Update(&self->skelAnime);

    Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.home.rot.y, 3, 0x400, 0x80);
    self->actor.world.rot.y = self->actor.shape.rot.y;

    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        func_80959624(self, play);
        self->actionFunc = func_809596A0;
    } else if ((self->actor.xzDistToPlayer < 120.0f) && Player_IsFacingActor(&self->actor, 0x3000, play)) {
        Actor_OfferTalk(&self->actor, play, 130.0f);
    }

    func_8095954C(self, play);
}

void func_80959A24(EnMk* self, PlayState* play) {
    SkelAnime_Update(&self->skelAnime);
    self->unk_27A |= 1;

    switch (Message_GetState(&play->msgCtx)) {
        case TEXT_STATE_CLOSING:
            break;

        case TEXT_STATE_EVENT:
            if (Message_ShouldAdvance(play)) {
                switch (Message_GetCurrentTextId()) {
                    case 0xFA1:
                    case 0xFA3:
                    case 0xFA4:
                    case 0xFAA:
                    case 0xFAE:
                        Message_ContinueTextbox(play, Message_GetCurrentTextId() + 1);
                        break;

                    case 0xFA2:
                        if (CHECK_WEEKEVENTREG(WEEKEVENTREG_CLEARED_GREAT_BAY_TEMPLE)) {
                            Message_CloseTextbox(play);
                            self->actionFunc = func_80959E18;
                        } else {
                            Message_ContinueTextbox(play, Message_GetCurrentTextId() + 1);
                        }
                        break;

                    case 0xFA5:
                    case 0xFA6:
                    case 0xFA7:
                    case 0xFA9:
                    case 0xFAB:
                    case 0xFAD:
                    case 0xFAF:
                    case 0xFB0:
                    case 0xFB2:
                    case 0xFBD:
                    case 0xFBE:
                    case 0xFBF:
                        Message_CloseTextbox(play);
                        self->actionFunc = func_80959E18;
                        break;

                    case 0xFA0:
                        SET_WEEKEVENTREG(WEEKEVENTREG_19_04);
                        Message_ContinueTextbox(play, 0xFA1);
                        break;

                    case 0xFA8:
                        SET_WEEKEVENTREG(WEEKEVENTREG_19_08);
                        if (CHECK_WEEKEVENTREG(WEEKEVENTREG_CLEARED_GREAT_BAY_TEMPLE)) {
                            Message_ContinueTextbox(play, 0xFBD);
                        } else {
                            Message_ContinueTextbox(play, 0xFA9);
                        }
                        break;

                    case 0xFAC:
                        SET_WEEKEVENTREG(WEEKEVENTREG_19_10);
                        if (CHECK_WEEKEVENTREG(WEEKEVENTREG_CLEARED_GREAT_BAY_TEMPLE)) {
                            Message_ContinueTextbox(play, 0xFBE);
                        } else {
                            Message_ContinueTextbox(play, 0xFAD);
                        }
                        break;

                    case 0xFB1:
                        SET_WEEKEVENTREG(WEEKEVENTREG_19_20);
                        Message_CloseTextbox(play);
                        self->actionFunc = func_80959E18;
                        break;

                    case 0xFB3:
                    case 0xFB4:
                        Message_CloseTextbox(play);
                        self->actionFunc = func_80959E18;
                        self->actor.flags &= ~ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
                        break;

                    case 0xFB5:
                        Message_CloseTextbox(play);
                        self->actionFunc = func_80959E18;
                        break;

                    default:
                        Message_CloseTextbox(play);
                        self->actionFunc = func_80959E18;
                        break;
                }
            }
            break;
    }
}

void func_80959C94(EnMk* self, PlayState* play) {
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->actionFunc = func_80959A24;
        self->unk_27A &= ~2;
        Message_StartTextbox(play, 0xFB3, &self->actor);
    } else {
        self->actor.flags |= ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
        Actor_OfferTalkExchange(&self->actor, play, 350.0f, 1000.0f, PLAYER_IA_MINUS1);
    }
}

#ifdef NON_MATCHING
// 25 words off (a two-word shift): the game stores unk_27A after clearing bit 0 and reloads it after home.rot.y to set
// bit 2, where armcc merges the two into one store (unk_27A as s16 tried). Grezzo: the turn is 0x3415 (mm 0x4E20).
void func_80959D28(EnMk* self, PlayState* play) {
    SkelAnime_Update(&self->skelAnime);

    if ((play->csCtx.state == CS_STATE_IDLE) && (self->actor.csId == CS_ID_NONE)) {
        if (CHECK_WEEKEVENTREG(WEEKEVENTREG_20_40)) {
            self->unk_27A &= ~1;
            self->actionFunc = func_80959774;
            self->actor.home.rot.y += 0x3415;
            self->unk_27A |= 4;
        } else {
            self->actionFunc = func_80959E18;
        }
        self->actor.csId = self->csIdList[0];
    } else {
        if (self->actor.csId != CS_ID_NONE) {
            if (CutsceneManager_IsNext(self->actor.csId, 0)) {
                CutsceneManager_StartWithPlayerCs(self->actor.csId, &self->actor);
                self->actor.csId = CS_ID_NONE;
            } else {
                CutsceneManager_Queue(self->actor.csId, 1);
            }
        }
        func_8095954C(self, play);
    }
}
#endif

#ifdef NON_MATCHING
// 5 words off, the game's length. The focus copy and torsoRot swap stack slots: the game puts the copy at sp+4
// and torsoRot at sp+16; armcc puts torsoRot at sp+4 and the copy at sp+12. Without mm's pad it is the same.
void EnMk_Update(Actor* thisx, PlayState* play) {
    s32 pad;
    EnMk* self = (EnMk*)thisx;
    Vec3s torsoRot;

    Collider_UpdateCylinder(&self->actor, &self->collider);
    FUN_002130a4(play, &play->colChkCtx, &self->collider.base);
    Actor_MoveWithGravity(&self->actor);
    Actor_UpdateBgCheckInfo(play, &self->actor, 0.0f, 0.0f, 0.0f, UPDBGCHECKINFO_FLAG_4);

    self->actionFunc(self, play);

    if ((self->unk_27A & 1) && !Cutscene_IsCueInChannel(play, 127)) {
        Actor_TrackPlayer(play, &self->actor, &self->headRot, &torsoRot, self->actor.focus.pos);
    } else {
        Math_SmoothStepToS(&self->headRot.x, 0, 6, 0x1838, 0x64);
        Math_SmoothStepToS(&self->headRot.y, 0, 6, 0x1838, 0x64);
    }
}
#endif

#ifdef NON_MATCHING
// The PostLimbDraw: keeps the head's place in the focus. 8 words off: the registers
// that keep the arguments, and the static's addresses, which only the build knows.
void FUN_002bcca8(void* arg0, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    static Vec3fCtor D_8095A2A0(1000.0f, -100.0f, 0.0f);
    EnMk* self = (EnMk*)thisx;

    if (limbIndex == MARINE_RESEARCHER_LIMB_HEAD) {
        FUN_00224540(&self->actor.focus.pos, mtx, &D_8095A2A0);
    }
}
#endif
}
