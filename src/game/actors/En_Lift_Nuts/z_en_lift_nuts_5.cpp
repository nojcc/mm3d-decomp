/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Lift_Nuts/z_en_lift_nuts.c.
 * EnLiftNuts_ResumeConversation, with EnLiftNuts_GetNumDaysWon inlined. `this` is `self`. MM3D's: the animations are
 * changed by Actor_ChangeAnimationByInfo2 and set the skeleton's unk_89 (0x4CB49C, 0x4CB4E8), which
 * EnLiftNuts_ChangeAnim does for both, and FUN_004cb670, where mm calls EnLiftNuts_SetupStartConversation, takes play
 * too (0x4CB548). */
#include "game/actors/En_Lift_Nuts/z_en_lift_nuts.h"

extern "C" {

#ifdef NON_MATCHING
// 32 words off: the registers of the actor, of the skeleton and of the table are another way round (0x4CB408).
static AnimationInfo sAnimationInfo[] = {
    { (struct AnimationHeader*)14, 1.5f, 0.0f, 0.0f, 0, -4.0f },
    { (struct AnimationHeader*)17, 1.0f, 0.0f, 0.0f, 0, -4.0f },
    { (struct AnimationHeader*)12, 1.0f, 0.0f, 0.0f, 2, -4.0f },
    { (struct AnimationHeader*)6, 1.0f, 0.0f, 0.0f, 2, -4.0f },
    { (struct AnimationHeader*)16, 1.0f, 0.0f, 0.0f, 2, -1.0f },
    { (struct AnimationHeader*)9, 1.0f, 0.0f, 0.0f, 0, -4.0f },
    { (struct AnimationHeader*)10, 1.0f, 0.0f, 0.0f, 2, -1.0f },
    { (struct AnimationHeader*)1, 1.0f, 0.0f, 0.0f, 2, -4.0f },
    { (struct AnimationHeader*)11, 0.0f, 0.0f, 0.0f, 2, -4.0f },
    { (struct AnimationHeader*)2, 1.0f, 0.0f, 0.0f, 0, -4.0f },
    { (struct AnimationHeader*)8, 1.0f, 0.0f, 0.0f, 2, -2.0f },
    { (struct AnimationHeader*)3, 1.0f, 0.0f, 0.0f, 0, -4.0f },
    { (struct AnimationHeader*)0, 1.0f, 0.0f, 0.0f, 2, -4.0f },
    { (struct AnimationHeader*)4, 1.0f, 0.0f, 0.0f, 2, -1.0f },
    { (struct AnimationHeader*)7, 1.0f, 0.0f, 0.0f, 0, -4.0f },
    { (struct AnimationHeader*)15, 1.0f, 0.0f, 0.0f, 0, -4.0f },
    { (struct AnimationHeader*)13, 1.0f, 0.0f, 0.0f, 2, -4.0f },
    { (struct AnimationHeader*)6, 1.0f, 4.0f, 0.0f, 2, -4.0f },
    { (struct AnimationHeader*)6, 1.0f, 9.0f, 0.0f, 2, 0.0f },
};

static void EnLiftNuts_ChangeAnim(SkelAnime* skelAnime, AnimationInfo* info, s32 animIndex) {
    Actor_ChangeAnimationByInfo2(skelAnime, info, animIndex);
    SkelAnime_SetUnk89(skelAnime, info[animIndex].animation == (struct AnimationHeader*)14);
}

static s32 EnLiftNuts_GetNumDaysWon(void) {
    s32 numDays = 0;

    if (CHECK_WEEKEVENTREG(WEEKEVENTREG_WON_DEKU_PLAYGROUND_DAY_1)) {
        numDays++;
    }

    if (CHECK_WEEKEVENTREG(WEEKEVENTREG_WON_DEKU_PLAYGROUND_DAY_2)) {
        numDays++;
    }

    if (CHECK_WEEKEVENTREG(WEEKEVENTREG_WON_DEKU_PLAYGROUND_DAY_3)) {
        numDays++;
    }

    return numDays;
}

void EnLiftNuts_ResumeConversation(EnLiftNuts* self, PlayState* play) {
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        if (CHECK_WEEKEVENTREG(WEEKEVENTREG_WON_DEKU_PLAYGROUND_DAY_1) &&
            CHECK_WEEKEVENTREG(WEEKEVENTREG_WON_DEKU_PLAYGROUND_DAY_2) && (CURRENT_DAY == 3)) {
            EnLiftNuts_ChangeAnim(&self->skelAnime, sAnimationInfo, 13);
            Message_StartTextbox(play, 0x27F5, &self->actor);
            self->textId = 0x27F5;
        } else if (EnLiftNuts_GetNumDaysWon() > 0) {
            EnLiftNuts_ChangeAnim(&self->skelAnime, sAnimationInfo, 1);
            Message_StartTextbox(play, 0x27F0, &self->actor);
            self->textId = 0x27F0;
        } else {
            Message_StartTextbox(play, 0x27F1, &self->actor);
            self->textId = 0x27F1;
        }
        self->actor.flags &= ~ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
        FUN_004cb670(self, play);
        switch (CURRENT_DAY) {
            case 1:
                SET_WEEKEVENTREG(WEEKEVENTREG_WON_DEKU_PLAYGROUND_DAY_1);
                break;

            case 2:
                SET_WEEKEVENTREG(WEEKEVENTREG_WON_DEKU_PLAYGROUND_DAY_2);
                break;

            case 3:
                SET_WEEKEVENTREG(WEEKEVENTREG_WON_DEKU_PLAYGROUND_DAY_3);
                break;

            default:
                break;
        }
    } else {
        Actor_OfferTalkExchangeEquiCylinder(&self->actor, play, 200.0f, PLAYER_IA_MINUS1);
    }
}
#endif
}
