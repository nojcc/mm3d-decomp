/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Zot/z_en_zot.c. Function bodies unchanged but for `this`, which is `self` in C++ as in
 * zeldaret/oot3d, and these MM3D differences:
 * - mm's play->msgCtx.currentTextId is Message_GetCurrentTextId() (include/z3Dmessage.h);
 * - unk_D80 (mm's unk_2D4) is an s16;
 * - the game queues Bombers' Notebook events: 27 when text 0x1263 closes (func_80B9765C), 210 and 211
 *   with text 0x12B0 (func_80B9849C);
 * - func_80B98AD0 also sets or clears bit 0x80 of unk_D84 with WEEKEVENTREG_41_20;
 * - func_80B97110 (static: MM3D inlines it) assigns each text id in its branch, where mm assigns a default
 *   first and overrides it; func_80B991E4 tests the text id with a switch, where mm compares a copy;
 * - func_80B97D6C's Animation_OnFrame tests are FUN_004cfac0 with MM3D's third argument, 2.0f / 3.
 * - func_80B98728 changes the touch screen to gUiScreens[UI_SCREEN_11] through UiScreenMgr::Get().ChangeScreen()
 *   where mm calls Message_ContinueTextbox(play, 0xFF), tests text 0x1293 with a switch where mm compares it, and
 *   inlines func_80B9854C (kept out of line).
 * func_80B98BF4, func_80B9854C and func_80B98728 do not match yet (NON_MATCHING). */
#include "game/actors/En_Zot/z_en_zot.h"

extern "C" {

void func_80B975F8(EnZot* self, PlayState* play) {
    func_80B96D4C(self);
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->actionFunc = func_80B973BC;
    } else {
        Actor_OfferTalkExchange(&self->actor, play, 10000.0f, 1000.0f, PLAYER_IA_NONE);
    }
}

void func_80B98F30(EnZot* self, PlayState* play) {
    if (Actor_HasParent(&self->actor, play)) {
        self->actor.parent = NULL;
        self->actionFunc = func_80B990A4;
    } else {
        Actor_OfferGetItem(&self->actor, play, GI_RUPEE_BLUE, 10000.0f, 50.0f);
    }
}

void func_80B979DC(EnZot* self, PlayState* play) {
    if (func_80B96E5C(self)) {
        self->actionFunc = func_80B97B5C;
        EnZot_ChangeAnim(self, ENZOT_ANIM_0, ANIMMODE_LOOP);
        self->actor.speed = 0.0f;
    } else {
        self->actor.speed = 1.5f;
    }
}

void func_80B97E0C(EnZot* self, PlayState* play) {
    if (self->unk_D84 & 0x40) {
        self->actionFunc = func_80B97D6C;
        EnZot_ChangeAnim(self, ENZOT_ANIM_3, ANIMMODE_LOOP);
    }
}

static void func_80B97110(EnZot* self, PlayState* play) {
    u16 textId;

    if (GET_PLAYER_FORM == PLAYER_FORM_ZORA) {
        if (CHECK_WEEKEVENTREG(WEEKEVENTREG_28_80)) {
            textId = 0x1261;
        } else {
            SET_WEEKEVENTREG(WEEKEVENTREG_28_80);
            textId = 0x125F;
        }
    } else {
        if (CHECK_WEEKEVENTREG(WEEKEVENTREG_28_40)) {
            textId = 0x125E;
        } else {
            SET_WEEKEVENTREG(WEEKEVENTREG_28_40);
            textId = 0x125C;
        }
    }
    Message_StartTextbox(play, textId, &self->actor);
}

void func_80B97194(EnZot* self, PlayState* play) {
    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        switch (Message_GetCurrentTextId()) {
            case 0x125C:
            case 0x125F:
                Message_ContinueTextbox(play, Message_GetCurrentTextId() + 1);
                break;

            case 0x125D:
            case 0x125E:
            case 0x1260:
            case 0x1261:
                Message_CloseTextbox(play);
                self->actionFunc = func_80B97240;
                break;
        }
    }
}

void func_80B97240(EnZot* self, PlayState* play) {
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->actionFunc = func_80B97194;
        func_80B97110(self, play);
    } else if ((self->actor.xzDistToPlayer < 100.0f) && Player_IsFacingActor(&self->actor, 0x3000, play) &&
               Actor_IsFacingPlayer(&self->actor, 0x3000)) {
        Actor_OfferTalk(&self->actor, play, 120.0f);
    }
}

void func_80B9765C(EnZot* self, PlayState* play) {
    func_80B96D4C(self);
    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        switch (Message_GetCurrentTextId()) {
            case 0x1262:
            case 0x1267:
            case 0x126A:
            case 0x126B:
                Message_ContinueTextbox(play, Message_GetCurrentTextId() + 1);
                break;

            default:
                if (Message_GetCurrentTextId() == 0x1263) {
                    Message_BombersNotebookQueueEvent(play, 27, -1);
                }
                Message_CloseTextbox(play);
                self->actionFunc = func_80B97708;
                break;
        }
    }
}

void func_80B9849C(EnZot* self, PlayState* play) {
    func_80B98348(self, play);
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        if (self->unk_D80 == 2) {
            Message_StartTextbox(play, 0x12AD, &self->actor);
        } else {
            Message_StartTextbox(play, 0x12B0, &self->actor);
            Message_BombersNotebookQueueEvent(play, 210, -1);
            Message_BombersNotebookQueueEvent(play, 211, 0x12B0);
        }
        self->actionFunc = func_80B98728;
    } else {
        Actor_OfferTalkExchange(&self->actor, play, 1000.0f, 1000.0f, PLAYER_IA_MINUS1);
    }
}

void func_80B98AD0(EnZot* self, PlayState* play) {
    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        switch (Message_GetCurrentTextId()) {
            case 0x12B1:
            case 0x12B4:
            case 0x12B7:
            case 0x12B9:
                Message_ContinueTextbox(play, Message_GetCurrentTextId() + 1);
                break;

            case 0x12B8:
                Message_CloseTextbox(play);
                self->actionFunc = func_80B98CA8;
                CLEAR_WEEKEVENTREG(WEEKEVENTREG_41_20);
                self->unk_D84 &= ~0x80;
                AudioOcarina_SetInstrument(OCARINA_INSTRUMENT_OFF);
                break;

            case 0x12BA:
                Message_CloseTextbox(play);
                self->actionFunc = func_80B98CA8;
                SET_WEEKEVENTREG(WEEKEVENTREG_41_20);
                self->unk_D84 |= 0x80;
                AudioOcarina_SetInstrument(OCARINA_INSTRUMENT_OFF);
                break;

            default:
                Message_CloseTextbox(play);
                self->actionFunc = func_80B98CA8;
                break;
        }
    }
}

#ifdef NON_MATCHING
// 5 words off: the flags word and the save pointer in other registers (r0/r1/r2).
void func_80B98BF4(EnZot* self, PlayState* play) {
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->actor.flags &= ~ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
        if (CHECK_WEEKEVENTREG(WEEKEVENTREG_41_20)) {
            Message_StartTextbox(play, 0x12B7, &self->actor);
            self->actionFunc = func_80B98AD0;
        } else {
            Message_StartTextbox(play, 0x12B9, &self->actor);
            self->actionFunc = func_80B98AD0;
        }
    } else {
        Actor_OfferTalk(&self->actor, play, 120.0f);
    }
}
#endif

void func_80B991E4(EnZot* self, PlayState* play) {
    Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 2, 0x800, 0x100);
    self->actor.world.rot.y = self->actor.shape.rot.y;
    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        switch (Message_GetCurrentTextId()) {
            case 0x12C6:
            case 0x12C7:
            case 0x12CA:
            case 0x12CB:
                Message_ContinueTextbox(play, Message_GetCurrentTextId() + 1);
                break;

            default:
                Message_CloseTextbox(play);
                self->actionFunc = func_80B992C0;
                EnZot_ChangeAnim(self, ENZOT_ANIM_1, ANIMMODE_LOOP);
                break;
        }
    }
}

static void func_80B97BF8(EnZot* self, PlayState* play) {
    u16 textId;

    if (GET_PLAYER_FORM == PLAYER_FORM_ZORA) {
        textId = 0x128C;
    } else {
        textId = 0x128B;
    }
    Message_StartTextbox(play, textId, &self->actor);
}

void func_80B97FD0(EnZot* self, PlayState* play) {
    Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.home.rot.y, 2, 0x800, 0x100);
    self->actor.world.rot.y = self->actor.shape.rot.y;
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->actionFunc = func_80B97E4C;
        func_80B97BF8(self, play);
    } else if (CHECK_WEEKEVENTREG(WEEKEVENTREG_38_08)) {
        if ((self->actor.xzDistToPlayer < 120.0f) && (GET_PLAYER_FORM == PLAYER_FORM_ZORA)) {
            self->unk_D84 |= 4;
            self->actionFunc = func_80B97E0C;
            EnZot_ChangeAnim(self, ENZOT_ANIM_6, ANIMMODE_ONCE);
        }
    } else if (Player_IsFacingActor(&self->actor, 0x3000, play) && (self->actor.xzDistToPlayer < 100.0f)) {
        Actor_OfferTalk(&self->actor, play, 120.0f);
    }
}

void func_80B98F94(EnZot* self, PlayState* play) {
    if (!(self->unk_D84 & 4)) {
        Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 2, 0x800, 0x100);
        self->actor.world.rot.y = self->actor.shape.rot.y;
    }

    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        switch (Message_GetCurrentTextId()) {
            case 0x12BB:
                self->unk_D84 &= ~4;
                FALLTHROUGH;
            case 0x12BC:
            case 0x12C0:
            case 0x12C3:
                Message_ContinueTextbox(play, Message_GetCurrentTextId() + 1);
                break;

            case 0x12BE:
                Message_CloseTextbox(play);
                self->actionFunc = func_80B98F30;
                func_80B98F30(self, play);
                break;

            default:
                Message_CloseTextbox(play);
                self->actionFunc = func_80B990A4;
                break;
        }
    }
}

void func_80B97D6C(EnZot* self, PlayState* play) {
    if (func_80B96E5C(self)) {
        self->actionFunc = func_80B97CC8;
        self->actor.speed = 0.0f;
        EnZot_ChangeAnim(self, ENZOT_ANIM_0, ANIMMODE_LOOP);
    } else {
        self->actor.speed = 8.0f;
    }

    if (FUN_004cfac0(&self->skelAnime, 0.0f, 2.0f / 3) || FUN_004cfac0(&self->skelAnime, 5.0f, 2.0f / 3)) {
        Actor_PlaySfx(&self->actor, NA_SE_EV_ZORA_WALK);
    }
}

void func_80B97E4C(EnZot* self, PlayState* play) {
    if (self->unk_D84 & 0x40) {
        EnZot_ChangeAnim(self, ENZOT_ANIM_0, ANIMMODE_LOOP);
    }

    if (!(self->unk_D84 & 4)) {
        Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 2, 0x800, 0x100);
        self->actor.world.rot.y = self->actor.shape.rot.y;
    }

    if ((Message_GetState(&play->msgCtx) != TEXT_STATE_EVENT) || !Message_ShouldAdvance(play)) {
        return;
    }

    switch (Message_GetCurrentTextId()) {
        case 0x128C:
            self->unk_D84 &= ~4;
            EnZot_ChangeAnim(self, ENZOT_ANIM_6, ANIMMODE_ONCE);
            Message_ContinueTextbox(play, Message_GetCurrentTextId() + 1);
            break;

        case 0x128D:
        case 0x128E:
        case 0x128F:
            Message_ContinueTextbox(play, Message_GetCurrentTextId() + 1);
            break;

        case 0x1290:
            Message_CloseTextbox(play);
            self->actionFunc = func_80B97D6C;
            self->unk_D84 |= 4;
            EnZot_ChangeAnim(self, ENZOT_ANIM_3, ANIMMODE_LOOP);
            SET_WEEKEVENTREG(WEEKEVENTREG_38_08);
            break;

        case 0x128B:
            Message_CloseTextbox(play);
            self->actionFunc = func_80B97FD0;
            break;

        default:
            break;
    }
}

#ifdef NON_MATCHING
// 20 words off: after Actor_HasParent the game clears parent first, as written; armcc b82 loads the flags and the
// action function first and clears parent last. func_80B98728 inlines this twice, so it is 23 words off unlinked
// (3 of them the guard's calls, which link to the game's words).
void func_80B9854C(EnZot* self, PlayState* play) {
    func_80B98348(self, play);
    if (Actor_HasParent(&self->actor, play)) {
        self->actor.parent = NULL;
        self->actionFunc = func_80B9849C;
        self->actor.flags |= ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
        Actor_OfferTalkExchange(&self->actor, play, 1000.0f, 1000.0f, PLAYER_IA_MINUS1);
    } else {
        Actor_OfferGetItem(&self->actor, play, self->unk_D80, 10000.0f, 50.0f);
    }
}

void func_80B98728(EnZot* self, PlayState* play) {
    func_80B98348(self, play);

    switch (Message_GetState(&play->msgCtx)) {
        case TEXT_STATE_CHOICE:
            if (Message_ShouldAdvance(play)) {
                switch (Message_GetCurrentTextId()) {
                    case 0x1293:
                        switch (Message_GetChoiceIndex()) {
                            case 0:
                                Audio_PlaySfx_MessageDecide();
                                Message_ContinueTextbox(play, 0x1294);
                                break;

                            case 1:
                                Audio_PlaySfx_MessageCancel();
                                Message_ContinueTextbox(play, 0x1298);
                                break;
                        }
                        break;
                }
            }
            break;

        case TEXT_STATE_EVENT:
            if (Message_ShouldAdvance(play)) {
                switch (Message_GetCurrentTextId()) {
                    case 0x1291:
                    case 0x1292:
                    case 0x1296:
                    case 0x1298:
                    case 0x1299:
                    case 0x129B:
                    case 0x129D:
                    case 0x129E:
                    case 0x12A0:
                    case 0x12A2:
                    case 0x12A3:
                    case 0x12A4:
                    case 0x12A6:
                    case 0x12A7:
                    case 0x12A8:
                    case 0x12AE:
                        Message_ContinueTextbox(play, Message_GetCurrentTextId() + 1);
                        break;

                    case 0x12A9:
                    case 0x12AA:
                        UiScreenMgr::Get().ChangeScreen(gUiScreens[UI_SCREEN_11]);
                        self->actionFunc = func_80B985EC;
                        break;

                    case 0x1294:
                        if (CURRENT_DAY == 3) {
                            Message_ContinueTextbox(play, 0x1296);
                        } else {
                            Message_ContinueTextbox(play, 0x1295);
                        }
                        break;

                    case 0x12AB:
                        Message_CloseTextbox(play);
                        self->actionFunc = func_80B98998;
                        break;

                    case 0x12AC:
                        Message_CloseTextbox(play);
                        self->unk_D80 = 2;
                        self->actionFunc = func_80B9854C;
                        func_80B9854C(self, play);
                        break;

                    case 0x12AF:
                        Message_CloseTextbox(play);
                        self->unk_D80 = 4;
                        self->actionFunc = func_80B9854C;
                        func_80B9854C(self, play);
                        break;

                    default:
                        Message_CloseTextbox(play);
                        self->actionFunc = func_80B98998;
                        self->actor.flags &= ~ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
                        break;
                }
            }
            break;
    }
}
#endif
}
