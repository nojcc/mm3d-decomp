/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Ginko_Man/z_en_ginko_man.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's in
 * EnGinkoMan_Stamp: mm's Animation_OnFrame(&skelAnime, 10.0f) and Animation_OnFrame(&skelAnime, endFrame) are
 * FUN_0022dc60 and FUN_004cfac0 with a step of 2.0f / 3 (the frame, 10.0f, is not scaled), and
 * Actor_ChangeAnimationByInfo is MM3D's second copy, Actor_ChangeAnimationByInfo2.
 * EnGinkoMan_SetupIdle is in z_en_ginko_man_2.cpp. Defined in this file, armcc inlines it into EnGinkoMan_BankAward2.
 * EnGinkoMan_SetupDialogue is out of line in EnGinkoMan_Stamp (0x4CAD20) and is not defined here: the function table
 * has no entry of its own for it (config/us/functions.csv counts it in the piece at 0x4CAC04).
 * EnGinkoMan_BankAward2 is mm's. */
#include "game/actors/En_Ginko_Man/z_en_ginko_man.h"

extern "C" {

void EnGinkoMan_Stamp(EnGinkoMan* self, PlayState* play) {
    if ((self->curTextId == 0x464) && FUN_0022dc60(&self->skelAnime, 10.0f, 2.0f / 3)) {
        Actor_PlaySfx(&self->actor, NA_SE_EV_HANKO); // "stamp"
    }

    if (FUN_004cfac0(&self->skelAnime, self->skelAnime.unk_3C.endFrame, 2.0f / 3)) {
        switch (self->curTextId) {
            case 0x464:
                Actor_ChangeAnimationByInfo2(&self->skelAnime, sEnGinkoManAnimationInfo, GINKO_ANIM_SITTING);
                Message_StartTextbox(play, 0x465, &self->actor);
                self->curTextId = 0x465;
                break;

            case 0x469:
                Actor_ChangeAnimationByInfo2(&self->skelAnime, sEnGinkoManAnimationInfo, GINKO_ANIM_SITTING);
                play->msgCtx.rupeesTotal = HS_GET_BANK_RUPEES();
                if ((CURRENT_DAY == 3) && (gCommonData.save.isNight == true)) {
                    Message_StartTextbox(play, 0x46C, &self->actor);
                    self->curTextId = 0x46C;
                } else {
                    Message_StartTextbox(play, 0x46A, &self->actor);
                    self->curTextId = 0x46A;
                }
                break;

            default:
                break;
        }

        EnGinkoMan_SetupDialogue(self);
    }
}

void EnGinkoMan_BankAward2(EnGinkoMan* self, PlayState* play) {
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_BANK_WALLET_UPGRADE) && (self->curTextId == 0x45B)) {
            SET_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_BANK_WALLET_UPGRADE);
            Message_StartTextbox(play, 0x47A, &self->actor);
            self->curTextId = 0x47A;
        } else {
            Actor_ChangeAnimationByInfo2(&self->skelAnime, sEnGinkoManAnimationInfo, GINKO_ANIM_SITTING);
            Message_StartTextbox(play, 0x47B, &self->actor);
            self->curTextId = 0x47B;
        }

        EnGinkoMan_SetupDialogue(self);
    } else if (self->curTextId == 0x45D) {
        if ((Message_GetState(&play->msgCtx) == TEXT_STATE_DONE) && Message_ShouldAdvance(play)) {
            if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_BANK_HEART_PIECE)) {
                SET_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_BANK_HEART_PIECE);
            }
            EnGinkoMan_SetupIdle(self);
        }
    } else {
        Actor_OfferTalkExchangeEquiCylinder(&self->actor, play, 500.0f, PLAYER_IA_MINUS1);
    }
}
}
