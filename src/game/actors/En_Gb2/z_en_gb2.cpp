/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Gb2/z_en_gb2.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's edits: func_80B10B5C
 * offers talk within 700 where mm's offers it within 300, and on the auto-accepted talk sets csIdIndex before it
 * clears unk_26C's 0x20 (mm's clears it first); func_80B11268 stores csIdList[0] before csIdIndex (mm's sets
 * csIdIndex first); func_80B0FEBC offers talk within 700 (mm's 300) and, after it ends the ocarina for the Song of
 * Healing, calls the MM3D-only FUN_001d8a2c(0); func_80B10584 tests distance and offers talk at 700 (mm's 300), and
 * for text 0x14E0 or 0x14E1 adds the MM3D-only Message_BombersNotebookQueueEvent(play, 0x12E, textId) after it sets
 * actionFunc; func_80B109DC offers talk within 700 (mm's 300); func_80B11048 tests distance against 700 (mm's 300)
 * and still offers talk at 200.
 * func_80B110F8 closes the message with FUN_001d17fc where mm sets msgMode and stateTimer (0x547300); func_80B0F97C
 * is static, as MM3D inlines it.
 * FUN_003211d4 is mm's EnGb2_Destroy, by the destroy slot of the actor's profile (named FUN_: other functions share
 * its code shape). MM3D's also frees the skeleton (FUN_001fd148, 0x3211F8). */
#include "game/actors/En_Gb2/z_en_gb2.h"
#include "z3Dmessage.h"
#include "z3Dsave.h"

extern "C" {

static s32 EnGb2_MustTalkManually(EnGb2* self, PlayState* play) {
    switch (Player_GetMask(play)) {
        case PLAYER_MASK_GIBDO:
            self->unk_26C |= 4;
            self->textId = 0x14E6;
            return false;

        case PLAYER_MASK_GARO:
            self->unk_26C |= 8;
            self->textId = 0x14E6;
            return false;

        case PLAYER_MASK_CAPTAIN:
            if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_TALKED_TO_CANYON_GUARD_WITH_CAPTAINS_HAT)) {
                self->textId = 0x14EB;
                return false;
            } else {
                self->textId = 0x14EE;
                return true;
            }

        default:
            if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_TALKED_TO_CANYON_GUARD_WITH_NO_MASK)) {
                self->textId = 0x14EF;
                return false;
            } else {
                self->textId = 0x14F4;
                return true;
            }
    }
}

void func_80B10B5C(EnGb2* self, PlayState* play) {
    if (Player_GetMask(play) != self->unk_28C) {
        self->unk_28C = Player_GetMask(play);
        self->unk_26C &= ~0x80;
        self->unk_26C &= ~0x20;
        self->unk_26C &= ~0x40;
    }

    if (EnGb2_MustTalkManually(self, play)) {
        self->unk_26C &= ~0x20;
        if (Actor_TalkOfferAccepted(&self->actor, &play->state) && (self->unk_26C & 0x40)) {
            if ((self->textId == 0x14EE) || (self->textId == 0x14F4)) {
                self->unk_26C |= 2;
            }
            Message_StartTextbox(play, self->textId, &self->actor);
            self->csIdIndex = 1;
            self->unk_26C &= ~0x40;
            self->actionFunc = func_80B10DAC;
        } else if ((self->actor.xzDistToPlayer < 700.0f) && self->actor.isLockedOn) {
            self->unk_26C |= 0x40;
            Actor_OfferTalk(&self->actor, play, 700.0f);
        }
    } else {
        self->unk_26C &= ~0x40;
        if (Actor_TalkOfferAccepted(&self->actor, &play->state) && (self->unk_26C & 0x20)) {
            self->actor.flags &= ~ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
            Message_StartTextbox(play, self->textId, &self->actor);
            if (self->textId == 0x14EB) {
                SET_WEEKEVENTREG(WEEKEVENTREG_TALKED_TO_CANYON_GUARD_WITH_CAPTAINS_HAT);
            } else if (self->textId == 0x14EF) {
                SET_WEEKEVENTREG(WEEKEVENTREG_TALKED_TO_CANYON_GUARD_WITH_NO_MASK);
            }
            self->csIdIndex = 0;
            self->unk_26C &= ~0x20;
            self->unk_26C |= 0x80;
            self->actionFunc = func_80B10DAC;
        } else if (self->actor.xzDistToPlayer < 700.0f) {
            if (!(self->unk_26C & 0x80)) {
                self->actor.flags |= ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
                self->unk_26C |= 0x20;
                Actor_OfferTalk(&self->actor, play, 700.0f);
            }
        }
    }
}

void func_80B11268(EnGb2* self, PlayState* play) {
    if (play->roomNum == 1) {
        self->csIdList[0] = self->actor.csId;
        self->csIdIndex = 0;
        if (Flags_GetClear(play, 2) && Flags_GetClear(play, 3) && Flags_GetClear(play, 4) && Flags_GetClear(play, 5)) {
            self->unk_28A = 0xFF;
            self->unk_26C &= ~0x100;
            self->actor.flags |= ACTOR_FLAG_ATTENTION_ENABLED;
            self->actor.draw = EnGb2_Draw;
            self->textId = 0x14F9;
            self->actionFunc = func_80B11048;
        } else {
            self->actionFunc = func_80B111AC;
        }
    }
}

void func_80B0FEBC(EnGb2* self, PlayState* play) {
    if ((play->msgCtx.ocarinaMode == OCARINA_MODE_EVENT) && (play->msgCtx.lastPlayedSong == OCARINA_SONG_HEALING)) {
        play->msgCtx.ocarinaMode = OCARINA_MODE_END;
        FUN_001d8a2c(0);
        SET_EVENTINF(EVENTINF_47);
        self->textId = 0x14D1;
        self->unk_288 = 10;
    }

    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        Message_StartTextbox(play, self->textId, &self->actor);
        self->actionFunc = func_80B0FFA8;
    } else if ((self->actor.xzDistToPlayer < 700.0f) || self->actor.isLockedOn) {
        Actor_OfferTalkNearColChkInfoCylinder(&self->actor, play);
    }
}

void func_80B10584(EnGb2* self, PlayState* play) {
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        Message_StartTextbox(play, self->textId, &self->actor);
        self->actor.flags &= ~ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
        self->actionFunc = func_80B10634;
        if ((self->textId == 0x14E0) || (self->textId == 0x14E1)) {
            Message_BombersNotebookQueueEvent(play, 0x12E, self->textId);
        }
    } else if (self->actor.xzDistToPlayer < 700.0f) {
        self->actor.flags |= ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
        Actor_OfferTalk(&self->actor, play, 700.0f);
    }
}

void func_80B10868(EnGb2* self, PlayState* play) {
    if (CutsceneManager_GetCurrentCsId() != self->csIdList[2]) {
        if (CutsceneManager_IsNext(self->csIdList[self->csIdIndex], 0)) {
            self->actionFunc = func_80B10A48;
            CutsceneManager_StartWithPlayerCsAndSetFlag(self->csIdList[self->csIdIndex], &self->actor);
        } else {
            CutsceneManager_Queue(self->csIdList[self->csIdIndex], 1);
        }
    } else {
        self->csIdIndex = 1;
        CutsceneManager_Queue(self->csIdList[self->csIdIndex], 1);
    }
}

void func_80B109DC(EnGb2* self, PlayState* play) {
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        Message_StartTextbox(play, self->textId, &self->actor);
        self->actionFunc = func_80B10634;
    } else {
        Actor_OfferTalkExchangeEquiCylinder(&self->actor, play, 700.0f, PLAYER_IA_MINUS1);
    }
}

void func_80B11048(EnGb2* self, PlayState* play) {
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->actor.flags &= ~ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
        Message_StartTextbox(play, self->textId, &self->actor);
        self->actionFunc = func_80B10DAC;
    } else if (self->actor.xzDistToPlayer < 700.0f) {
        self->actor.flags |= ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
        Actor_OfferTalk(&self->actor, play, 200.0f);
    }
}

static u16 func_80B0F97C(EnGb2* self) {
    switch (self->textId) {
        case 0x14F5:
            return 0x14F6;

        case 0x14F6:
            return 0x14F7;

        case 0x14F7:
            SET_WEEKEVENTREG(WEEKEVENTREG_76_80);
            self->unk_26C |= 2;
            return 0x14F8;

        case 0x14F9:
            return 0x14FA;

        case 0x14FA:
            self->unk_26C |= 2;
            return 0x14FB;

        default:
            return 0;
    }
}

void func_80B110F8(EnGb2* self, PlayState* play) {
    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        if (self->unk_26C & 2) {
            FUN_001d17fc(MessageMgr_Get()->window, 1);
            self->unk_26C &= ~2;
            self->actionFunc = func_80B10A48;
        } else {
            self->textId = func_80B0F97C(self);
            Message_StartTextbox(play, self->textId, &self->actor);
        }
    }
}

void FUN_003211d4(Actor* thisx, PlayState* play) {
    EnGb2* self = (EnGb2*)thisx;

    Collider_DestroyCylinder(play, &self->collider);
    FUN_001fd148(&self->skelAnime);
}
}
