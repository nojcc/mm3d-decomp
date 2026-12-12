/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Zos/z_en_zos.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's
 * EnZos_ChangeAnim and SkelAnime_Update copy. func_80BBAFFC morphs only out of the shortened playing animations
 * (MM3D only).
 * func_80BBBB84's ChangeAnim calls pass true and -5.0f (mm's ChangeAnim takes the index and the mode).
 * func_80BBB8AC (NON_MATCHING) changes the touch screen to gUiScreens[UI_SCREEN_9] through
 * UiScreenMgr::Get().ChangeScreen() where mm calls Message_ContinueTextbox(play, 0xFF), reads the text id as
 * MessageMgr_Get()->window->textId (mm's msgCtx.currentTextId) and changes animations with -4.0f morph frames.
 */
#include "game/actors/En_Zos/z_en_zos.h"

extern "C" {

void func_80BBB2C4(EnZos* self, PlayState* play) {
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        Message_StartTextbox(play, 0x124F, &self->actor);
        self->actionFunc = func_80BBB8AC;
        self->actor.flags &= ~ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
    } else {
        Actor_OfferTalkExchange(&self->actor, play, 1000.0f, 1000.0f, PLAYER_IA_MINUS1);
    }
}

s32 func_80BBAFFC(EnZos* self, PlayState* play) {
    f32 morphFrames = 0.0f;

    if (FUN_004cfab0(&self->skelAnime)) {
        s16 nextAnim = TRUNCF_BINANG(Rand_ZeroFloat(4.0f));

        if ((self->animIndex == EN_ZOS_ANIM_PLAY_RIGHT_SHORTENED) ||
            (self->animIndex == EN_ZOS_ANIM_PLAY_LEFT_SHORTENED)) {
            morphFrames = -5.0f;
        }
        switch (nextAnim) {
            case 0:
                EnZos_ChangeAnim(self, EN_ZOS_ANIM_PLAY_RIGHT, ANIMMODE_ONCE, false, morphFrames);
                break;

            case 1:
                EnZos_ChangeAnim(self, EN_ZOS_ANIM_PLAY_LEFT, ANIMMODE_ONCE, false, morphFrames);
                break;

            case 2:
                EnZos_ChangeAnim(self, EN_ZOS_ANIM_PLAY_RIGHT_SHORTENED, ANIMMODE_ONCE, false, morphFrames);
                break;

            default:
                EnZos_ChangeAnim(self, EN_ZOS_ANIM_PLAY_LEFT_SHORTENED, ANIMMODE_ONCE, false, morphFrames);
                break;
        }
        return true;
    }
    return false;
}

void func_80BBC070(EnZos* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
    Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 2, 0x1000, 0x200);
    self->actor.world.rot.y = self->actor.shape.rot.y;

    switch (Message_GetState(&play->msgCtx)) {
        case TEXT_STATE_EVENT:
            if (Message_ShouldAdvance(play)) {
                EnZos_ChangeAnim(self, EN_ZOS_ANIM_HANDS_ON_HIPS, ANIMMODE_LOOP, true, -5.0f);
                Message_CloseTextbox(play);
                self->actionFunc = func_80BBC14C;
                self->unk_2B6 |= 1;
            }
            break;

        case TEXT_STATE_CLOSING:
            EnZos_ChangeAnim(self, EN_ZOS_ANIM_HANDS_ON_HIPS, ANIMMODE_LOOP, true, -5.0f);
            self->actionFunc = func_80BBC14C;
            self->unk_2B6 |= 1;
            break;
    }
}

#ifdef NON_MATCHING
// 2 words off: MM3D saves thisx to r4 before play to r5; here the two moves come the other way round.
void EnZos_Update(Actor* thisx, PlayState* play) {
    s32 pad;
    EnZos* self = (EnZos*)thisx;

    Actor_MoveWithGravity(&self->actor);
    Collider_UpdateCylinder(&self->actor, &self->collider);
    FUN_002130a4(play, &play->colChkCtx, &self->collider.base);
    Actor_UpdateBgCheckInfo(play, &self->actor, 10.0f, 10.0f, 30.0f, UPDBGCHECKINFO_FLAG_4);

    self->actionFunc(self, play);

    if (DECR(self->blinkTimer) == 0) {
        self->blinkTimer = Rand_S16Offset(60, 60);
    }

    self->eyeIndex = self->blinkTimer;
    if (self->eyeIndex >= 3) {
        self->eyeIndex = 0;
    }
}
#endif

#ifdef NON_MATCHING
// 34 words off unlinked (3 of them the guard's calls, which link to the game's words): after Math_SmoothStepToS the
// game copies shape.rot.y with LDRH and loads it again with LDRSH for the comparison; armcc b82 compares the value
// its copy loaded, one word fewer, so every later word moves by one.
void func_80BBB8AC(EnZos* self, PlayState* play) {
    s32 pad;
    Player* player = GET_PLAYER(play);

    FUN_004cfab0(&self->skelAnime);

    if (!(self->unk_2B6 & 0x10)) {
        Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 2, 0x1000, 0x200);
        self->actor.world.rot.y = self->actor.shape.rot.y;
        if ((self->unk_2B6 & 0x80) && (self->actor.yawTowardsPlayer == self->actor.shape.rot.y)) {
            EnZos_ChangeAnim(self, EN_ZOS_ANIM_TALK_FOOT_TAP, ANIMMODE_LOOP, true, -4.0f);
        }
    }

    if ((Message_GetState(&play->msgCtx) != TEXT_STATE_EVENT) || !Message_ShouldAdvance(play)) {
        return;
    }

    switch ((u16)MessageMgr_Get()->window->textId) {
        case 0x1237:
            player->exchangeItemAction = PLAYER_IA_NONE;
            FALLTHROUGH;
        case 0x1238:
        case 0x123A:
        case 0x123B:
        case 0x123C:
        case 0x123E:
        case 0x123F:
            Message_ContinueTextbox(play, MessageMgr_Get()->window->textId + 1);
            break;

        case 0x1244:
            self->unk_2B6 &= ~0x10;
            EnZos_ChangeAnim(self, EN_ZOS_ANIM_TALK_HANDS_ON_HIPS, ANIMMODE_LOOP, true, -4.0f);
            Message_ContinueTextbox(play, MessageMgr_Get()->window->textId + 1);
            break;

        case 0x1232:
        case 0x1241:
            player->exchangeItemAction = PLAYER_IA_NONE;
            FALLTHROUGH;
        case 0x1239:
        case 0x1246:
            EnZos_ChangeAnim(self, EN_ZOS_ANIM_TALK_HANDS_ON_HIPS, ANIMMODE_LOOP, true, -4.0f);
            Message_ContinueTextbox(play, MessageMgr_Get()->window->textId + 1);
            break;

        case 0x1233:
            EnZos_ChangeAnim(self, EN_ZOS_ANIM_TALK_ARMS_OUT, ANIMMODE_LOOP, true, -4.0f);
            Message_ContinueTextbox(play, MessageMgr_Get()->window->textId + 1);
            break;

        case 0x1245:
        case 0x1248:
            EnZos_ChangeAnim(self, EN_ZOS_ANIM_TALK_FOOT_TAP, ANIMMODE_LOOP, true, -4.0f);
            Message_ContinueTextbox(play, MessageMgr_Get()->window->textId + 1);
            break;

        case 0x1231:
            UiScreenMgr::Get().ChangeScreen(gUiScreens[UI_SCREEN_9]);
            self->actionFunc = func_80BBB718;
            break;

        case 0x1243:
        case 0x1249:
            EnZos_ChangeAnim(self, EN_ZOS_ANIM_HANDS_ON_HIPS, ANIMMODE_LOOP, true, -4.0f);
            Message_CloseTextbox(play);
            self->actionFunc = func_80BBBDE0;
            self->unk_2B6 |= 1;
            break;

        case 0x1234:
        case 0x123D:
        case 0x1242:
            EnZos_ChangeAnim(self, EN_ZOS_ANIM_HANDS_ON_HIPS, ANIMMODE_LOOP, true, -4.0f);
            Actor_TalkOfferAccepted(&self->actor, &play->state);
            Message_CloseTextbox(play);
            self->actionFunc = func_80BBBDE0;
            self->unk_2B6 |= 1;
            break;

        case 0x1236:
            EnZos_ChangeAnim(self, EN_ZOS_ANIM_HANDS_ON_HIPS, ANIMMODE_LOOP, true, -4.0f);
            Message_CloseTextbox(play);
            self->actionFunc = func_80BBBDE0;
            self->unk_2B6 |= 1;
            break;

        default:
            Message_CloseTextbox(play);
            self->actionFunc = func_80BBBDE0;
            self->unk_2B6 |= 1;
            break;
    }
}
#endif

void func_80BBBB84(EnZos* self, PlayState* play) {
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->actor.flags &= ~ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
        if (GET_PLAYER_FORM == PLAYER_FORM_ZORA) {
            Message_StartTextbox(play, 0x1248, &self->actor);
            self->actionFunc = func_80BBB8AC;
            EnZos_ChangeAnim(self, EN_ZOS_ANIM_TALK_HANDS_ON_HIPS, ANIMMODE_LOOP, true, -5.0f);
            self->unk_2B6 |= 2;
        } else if (CHECK_WEEKEVENTREG(WEEKEVENTREG_41_10)) {
            Message_StartTextbox(play, 0x124A, &self->actor);
            self->actionFunc = func_80BBB8AC;
            EnZos_ChangeAnim(self, EN_ZOS_ANIM_TALK_HANDS_ON_HIPS, ANIMMODE_LOOP, true, -5.0f);
        } else {
            SET_WEEKEVENTREG(WEEKEVENTREG_41_10);
            Message_StartTextbox(play, 0x124B, &self->actor);
            self->actionFunc = func_80BBB574;
            EnZos_ChangeAnim(self, EN_ZOS_ANIM_INSPIRED, ANIMMODE_ONCE, true, -5.0f);
            self->unk_2B6 |= 0x10;
        }
    } else {
        Actor_OfferTalk(&self->actor, play, 300.0f);
    }
}
}
