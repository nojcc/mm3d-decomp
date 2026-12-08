/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Zod/z_en_zod.c.
 * Function bodies as in mm but for `this`, which is `self` in C++ as in zeldaret/oot3d, and these MM3D
 * differences:
 * - func_80BAFA44 (inlined into func_80BAFB84) picks 0x1252 or 0x1251 in an if/else where mm sets 0x1251 first
 *   and overrides it;
 * - func_80BAFE34 raises fogNear by 133 or 20 a frame (mm's 200 and 30, times 2/3 for 30 fps), clamps it at
 *   1000 (mm: 999) and resets it to 0 (mm: -1).
 */
#include "game/actors/En_Zod/z_en_zod.h"

extern "C" {

void func_80BAFADC(EnZod* self, PlayState* play) {
    u8 talkState;

    EnZod_UpdateAnimation(self);
    talkState = Message_GetState(&play->msgCtx);
    if (talkState != TEXT_STATE_CLOSING) {
        if ((talkState == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
            Message_CloseTextbox(play);
            self->actionFunc = func_80BAFB84;
            EnZod_ChangeAnim(self, ENZOD_ANIM_PLAYING_LENTO, ANIMMODE_ONCE);
        }
    } else {
        self->actionFunc = func_80BAFB84;
        EnZod_ChangeAnim(self, ENZOD_ANIM_PLAYING_LENTO, ANIMMODE_ONCE);
    }
}

static s32 EnZod_PlayerIsFacingTijo(EnZod* self, PlayState* play) {
    if ((self->actor.playerHeightRel < 30.0f) && (self->actor.xzDistToPlayer < 200.0f) &&
        Player_IsFacingActor(&self->actor, 0x3000, play) && Actor_IsFacingPlayer(&self->actor, 0x3000)) {
        return true;
    } else {
        return false;
    }
}

static void func_80BAFA44(EnZod* self, PlayState* play) {
    u16 textId;

    if (GET_PLAYER_FORM == PLAYER_FORM_ZORA) {
        if (CHECK_WEEKEVENTREG(WEEKEVENTREG_79_01)) {
            textId = 0x1253;
        } else {
            if (CHECK_WEEKEVENTREG(WEEKEVENTREG_78_20)) {
                textId = 0x1252;
            } else {
                textId = 0x1251;
                SET_WEEKEVENTREG(WEEKEVENTREG_78_20);
            }
        }
    } else {
        textId = 0x1250;
    }

    EnZod_ChangeAnim(self, ENZOD_ANIM_PLAYING_VIVACE, ANIMMODE_ONCE);
    Message_StartTextbox(play, textId, &self->actor);
}

void func_80BAFB84(EnZod* self, PlayState* play) {
    EnZod_UpdateAnimation(self);

    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        func_80BAFA44(self, play);
        self->actionFunc = func_80BAFADC;
    } else if (EnZod_PlayerIsFacingTijo(self, play)) {
        Actor_OfferTalk(&self->actor, play, 210.0f);
    }
}

void func_80BAFE34(EnZod* self, PlayState* play) {
    EnZod_UpdateAnimation(self);
    if (self->fogNear < 799) {
        self->fogNear += 133;
    } else {
        self->fogNear += 20;
    }

    if (self->fogNear > 1000) {
        self->fogNear = 1000;
    }

    if (Cutscene_IsCueInChannel(play, CS_CMD_ACTOR_CUE_515)) {
        if (play->csCtx.actorCues[Cutscene_GetCueChannel(play, CS_CMD_ACTOR_CUE_515)]->id == 1) {
            self->actionFunc = func_80BAFF14;
            self->fogNear = 0;
        }
    } else {
        self->actionFunc = func_80BAFF14;
        self->fogNear = 0;
    }
}
}
