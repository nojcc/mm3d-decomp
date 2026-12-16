/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Kgy/z_en_kgy.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d; func_80B40E18 is static here
 * because MM3D inlines it.
 * func_80B41ACC reads the item action with FUN_0046870c(play, 0) and no Message_GetState test first (mm tests
 * TEXT_STATE_PAUSE_MENU), takes the last branch on itemAction < PLAYER_IA_NONE (mm's <= PLAYER_IA_MINUS1), and
 * pauses the message with FUN_00606b1c(MessageMgr_Get()->window, 1) where mm sets msgCtx.msgLength to 0;
 * func_80B40D00 and func_80B41368 are static (MM3D inlines them), and func_80B41368's timer is 30 (mm's 20, 30
 * frames a second). In the NON_MATCHING functions MM3D's func_80B419B0 and func_80B42714 move on to
 * func_80B417B8 / func_80B42660 only while the window's message is not 0xC37 (MessageMgr_Get()->window->textId),
 * func_80B4296C and func_80B42D28 update the skeleton a second time after an animation ends, and
 * EnKgy_ChangeAnimLoopMorph is static (MM3D inlines it). 0x3EA49C is func_80B42660 and 0x3BF6F0 func_80B419B0:
 * func_80B419B0 calls func_80B4163C (0x3E4AF4), func_80B42714 and func_80B42660 update the skeleton inline.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6).
 */
#include "game/actors/En_Kgy/z_en_kgy.h"

extern "C" {

static void func_80B40E18(EnKgy* self, u16 textId) {
    if (self->zubora != NULL) {
        self->zubora->actor.textId = textId;
    }
}

void func_80B41CBC(EnKgy* self, PlayState* play) {
    SkelAnime_Update(&self->skelAnime);
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->actor.flags &= ~ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
        func_80B40E18(self, self->actor.textId);
        self->actionFunc = func_80B41E18;
        func_80B411DC(self, play, 4);
    } else {
        Actor_OfferTalkExchange(&self->actor, play, 1000.0f, 1000.0f, PLAYER_IA_MINUS1);
    }
}

void func_80B41C54(EnKgy* self, PlayState* play) {
    SkelAnime_Update(&self->skelAnime);
    if (Actor_TextboxIsClosing(&self->actor, play)) {
        self->actionFunc = func_80B41C30;
        self->actor.flags &= ~ACTOR_FLAG_TALK;
    }
    func_80B40EE8(self, play);
}

void func_80B41A48(EnKgy* self, PlayState* play) {
    SkelAnime_Update(&self->skelAnime);
    if (self->unk_2E4 > 0) {
        self->unk_2E4--;
    } else {
        play->nextEntrance = play->setupExitList[ENKGY_GET_1F(&self->actor)];
        play->transitionTrigger = TRANS_TRIGGER_START;
    }
}

static void func_80B40D00(PlayState* play) {
    gCommonData.save.permanentSceneFlags[play->sceneNum].unk_14 |= 4;
}

static void func_80B41368(EnKgy* self, PlayState* play, s32 arg2) {
    CutsceneManager_Stop(self->csIdList[self->csIdIndex]);
    func_80B411DC(self, play, arg2);
    self->unk_2E6 = 30;
    self->unk_29C |= 2;
}

void func_80B41ACC(EnKgy* self, PlayState* play) {
    s32 itemAction;
    Player* player = GET_PLAYER(play);

    SkelAnime_Update(&self->skelAnime);
    itemAction = FUN_0046870c(play, 0);
    if (itemAction != PLAYER_IA_NONE) {
        self->actionFunc = func_80B41E18;
    }

    if (itemAction > PLAYER_IA_NONE) {
        Message_CloseTextbox(play);
        if (itemAction == PLAYER_IA_BOTTLE_GOLD_DUST) {
            if (self->unk_29C & 0x10) {
                self->actor.textId = 0xC55;
                player->actor.textId = 0xC55;
            } else {
                self->actor.textId = 0xC46;
                player->actor.textId = 0xC46;
                func_80B40D00(play);
            }
        } else if (self->unk_29C & 0x10) {
            self->actor.textId = 0xC57;
            player->actor.textId = 0xC57;
        } else {
            self->actor.textId = 0xC47;
            player->actor.textId = 0xC47;
        }
        self->unk_29C |= 8;
    } else if (itemAction < PLAYER_IA_NONE) {
        if (self->unk_29C & 0x10) {
            self->actor.textId = 0xC57;
        } else {
            self->actor.textId = 0xC47;
        }
        player->actor.textId = 0;
        FUN_00606b1c(MessageMgr_Get()->window, 1);
        func_80B41368(self, play, 4);
    }
    func_80B40EE8(self, play);
}

#ifdef NON_MATCHING
static void EnKgy_ChangeAnimLoopMorph(EnKgy* self, s16 animIndex) {
    if (self->animIndex != animIndex) {
        EnKgy_ChangeAnim(self, animIndex, ANIMMODE_LOOP, -5.0f);
    }
}

// 9 words off: the game clears ACTOR_FLAG_TALK into r1 and stores actionFunc before the flags, where armcc stores
// the flags first (and swaps r0/r1 for the zubora's textId).
void func_80B417B8(EnKgy* self, PlayState* play) {
    func_80B4163C(self, play);
    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        Message_CloseTextbox(play);
        func_80B413C8(self);
        self->actor.flags &= ~ACTOR_FLAG_TALK;
        self->actionFunc = func_80B419B0;
        func_80B40E18(self, 7);
    }
    func_80B40EE8(self, play);
}

// 6 words off: register allocation only (the game keeps play in r5 and the player in r6, armcc the other way).
void func_80B419B0(EnKgy* self, PlayState* play) {
    s32 pad;
    Player* player = GET_PLAYER(play);

    func_80B4163C(self, play);
    if (Actor_TalkOfferAccepted(&self->actor, &play->state) || (&self->actor == player->talkActor)) {
        func_80B411DC(self, play, 4);
        func_80B40E18(self, self->actor.textId);
        if (self->actor.textId == 0xC37) {
            if (MessageMgr_Get()->window->textId != 0xC37) {
                self->actionFunc = func_80B417B8;
            }
        } else {
            self->actionFunc = func_80B418C4;
        }
    }
}

// 7 words off: register allocation only (the game keeps the player in r7 and saves r4-r8, armcc uses r5).
void func_80B42508(EnKgy* self, PlayState* play) {
    s32 pad;
    Player* player = GET_PLAYER(play);

    SkelAnime_Update(&self->skelAnime);
    CopyF32(&self->actor.focus.pos.x, &self->unk_2A8.x);
    CopyF32(&self->actor.focus.pos.y, &self->unk_2A8.y);
    CopyF32(&self->actor.focus.pos.z, &self->unk_2A8.z);
    if (Actor_TalkOfferAccepted(&self->actor, &play->state) || (&self->actor == player->talkActor)) {
        self->actionFunc = func_80B41E18;
        func_80B411DC(self, play, 4);
        func_80B40E18(self, self->actor.textId);
    }
}

// 21 words off: the game reads animIndex and textId at pool offsets (0xAE2, 0x11A from self), armcc through a
// hoisted self + 0xA00, which moves the focus copies' registers.
void func_80B425A0(EnKgy* self, PlayState* play) {
    SkelAnime_Update(&self->skelAnime);
    CopyF32(&self->actor.focus.pos.x, &self->unk_2A8.x);
    CopyF32(&self->actor.focus.pos.y, &self->unk_2A8.y);
    CopyF32(&self->actor.focus.pos.z, &self->unk_2A8.z);
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->actionFunc = func_80B41E18;
        EnKgy_ChangeAnimLoopMorph(self, ENKGY_ANIM_1);
        func_80B411DC(self, play, 0);
        func_80B40E18(self, self->actor.textId);
    } else if (self->actor.xzDistToPlayer < 200.0f) {
        Actor_OfferTalk(&self->actor, play, 210.0f);
    }
}

// 22 words off: the game keeps self in r5 and play in r6 (r4 saved but unused), armcc r4 and r5; the flags and
// actionFunc stores are ordered as in func_80B417B8.
void func_80B42660(EnKgy* self, PlayState* play) {
    SkelAnime_Update(&self->skelAnime);
    CopyF32(&self->actor.focus.pos.x, &self->unk_2A8.x);
    CopyF32(&self->actor.focus.pos.y, &self->unk_2A8.y);
    CopyF32(&self->actor.focus.pos.z, &self->unk_2A8.z);
    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        Message_CloseTextbox(play);
        func_80B413C8(self);
        self->actor.flags &= ~ACTOR_FLAG_TALK;
        self->actionFunc = func_80B42714;
        func_80B40E18(self, 7);
    }
    func_80B40EE8(self, play);
}

// 11 words off: register allocation only (the player in r7 with r4-r8 saved, and the textId base in r2, where
// armcc uses r5 and r1).
void func_80B42714(EnKgy* self, PlayState* play) {
    s32 pad;
    Player* player = GET_PLAYER(play);

    SkelAnime_Update(&self->skelAnime);
    CopyF32(&self->actor.focus.pos.x, &self->unk_2A8.x);
    CopyF32(&self->actor.focus.pos.y, &self->unk_2A8.y);
    CopyF32(&self->actor.focus.pos.z, &self->unk_2A8.z);
    if (Actor_TalkOfferAccepted(&self->actor, &play->state) || (&self->actor == player->talkActor)) {
        func_80B411DC(self, play, 4);
        func_80B40E18(self, self->actor.textId);
        if (self->actor.textId == 0xC37) {
            if (MessageMgr_Get()->window->textId != 0xC37) {
                self->actionFunc = func_80B42660;
            }
        } else {
            self->actionFunc = func_80B41E18;
        }
    }
}

// 19 words off: the game reads unk_2A8.y and .z from self, armcc through the self + 0xA00 it hoisted for
// animIndex, and the r0/r1 roles around the copies and the zubora's textId are swapped.
void func_80B4296C(EnKgy* self, PlayState* play) {
    if (SkelAnime_Update(&self->skelAnime)) {
        if (self->animIndex == ENKGY_ANIM_8) {
            EnKgy_ChangeAnimLoopMorph(self, ENKGY_ANIM_2);
        }
        SkelAnime_Update(&self->skelAnime);
    }

    CopyF32(&self->actor.focus.pos.x, &self->unk_2A8.x);
    CopyF32(&self->actor.focus.pos.y, &self->unk_2A8.y);
    CopyF32(&self->actor.focus.pos.z, &self->unk_2A8.z);
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->actionFunc = func_80B427C8;
        if (self->animIndex == ENKGY_ANIM_4) {
            EnKgy_ChangeAnimLoopMorph(self, ENKGY_ANIM_7);
        } else {
            EnKgy_ChangeAnim(self, ENKGY_ANIM_5, ANIMMODE_ONCE, -5.0f);
        }
        func_80B411DC(self, play, 0);
        func_80B40E18(self, self->actor.textId);
        self->actor.flags &= ~ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
    } else {
        self->actor.flags |= ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
        Actor_OfferTalkExchange(&self->actor, play, 1000.0f, 1000.0f, PLAYER_IA_NONE);
    }
}

// 34 words off: as func_80B4296C (the copies through the hoisted base), with the bases self + 0xA00 and
// self + 0x100 and play in r6, r5 and r8 where armcc uses r5, r6 and r9.
void func_80B42D28(EnKgy* self, PlayState* play) {
    if (SkelAnime_Update(&self->skelAnime)) {
        if (self->animIndex == ENKGY_ANIM_8) {
            EnKgy_ChangeAnimLoopMorph(self, ENKGY_ANIM_2);
        }
        SkelAnime_Update(&self->skelAnime);
    }

    CopyF32(&self->actor.focus.pos.x, &self->unk_2A8.x);
    CopyF32(&self->actor.focus.pos.y, &self->unk_2A8.y);
    CopyF32(&self->actor.focus.pos.z, &self->unk_2A8.z);
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->actionFunc = func_80B42A8C;
        if (self->actor.textId == 0xC2D) {
            EnKgy_ChangeAnimLoopMorph(self, ENKGY_ANIM_1);
        } else {
            EnKgy_ChangeAnim(self, ENKGY_ANIM_5, ANIMMODE_ONCE, -5.0f);
            SET_WEEKEVENTREG(WEEKEVENTREG_20_80);
        }
        func_80B411DC(self, play, 0);
        func_80B40E18(self, self->actor.textId);
    } else {
        if (Flags_GetSwitch(play, ENKGY_GET_SWITCH_FLAG(&self->actor))) {
            self->actor.textId = 0xC30;
            self->actionFunc = func_80B4296C;
            SET_WEEKEVENTREG(WEEKEVENTREG_21_01);
        } else if (self->actor.xzDistToPlayer < 200.0f) {
            if (self->animIndex == ENKGY_ANIM_4) {
                self->actor.textId = 0xC2D;
            } else {
                self->actor.textId = 0xC1D;
            }
            Actor_OfferTalk(&self->actor, play, 210.0f);
        }

        if ((self->animIndex == ENKGY_ANIM_0) && (self->actor.xzDistToPlayer < 200.0f)) {
            EnKgy_ChangeAnim(self, ENKGY_ANIM_8, ANIMMODE_ONCE, 5.0f);
        }
    }
}
#endif

void func_80B41C30(EnKgy* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (&self->actor != player->talkActor) {
        self->actionFunc = func_80B42508;
    }
}
}
