/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Jg/z_en_jg.c.
 * Its own unit: EnJg_GetStartingConversationTextId is static in z_en_jg.cpp, where EnJg_GoronShrineIdle
 * inlines it. A second caller in that file would keep the helper out of line.
 * MM3D's: the last frame comes from FUN_00240c08 and the freeze starts on FUN_0022dc60 of that frame at
 * 2/3 speed, where mm compares curFrame with Animation_GetLastFrame. The freeze sound is 0x10003B2
 * (mm's NA_SE_EV_FREEZE_S). The talk action is FUN_00322a4c (mm's EnJg_SetupTalk). `this` is `self`. */
#include "game/actors/En_Jg/z_en_jg.h"

extern "C" {

#define NA_SE_EV_FREEZE_S 0x10003B2

#ifdef NON_MATCHING
// 11 off. 0xDAE is loaded into r7 and 0xDB6 (0xDAE + 8) into r9; the game has those registers the other way,
// so the move of the chosen text id into the stored register sits on the other return.
static s32 EnJg_GetStartingConversationTextId(EnJg* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (!EN_JG_IS_IN_GORON_SHRINE(&self->actor)) {
        if (player->transformation == PLAYER_FORM_GORON) {
            if (CHECK_WEEKEVENTREG(WEEKEVENTREG_24_10) || CHECK_QUEST_ITEM(QUEST_SONG_LULLABY) ||
                CHECK_QUEST_ITEM(QUEST_SONG_LULLABY_INTRO)) {
                // The player has already talked as a Goron at least once.
                return 0xDBC; // Following me won't do you any good
            }

            // The player has never talked as a Goron.
            return 0xDB6; // "Hunh???"
        }

        if (CHECK_WEEKEVENTREG(WEEKEVENTREG_24_20)) {
            // The player has already talked as a non-Goron at least once.
            return 0xDB5; // This is our problem (repeat)
        }

        // The player has never talked as a non-Goron.
        return 0xDAE; // Do you have business with the Elder?
    }

    if (player->transformation == PLAYER_FORM_GORON) {
        if (CHECK_WEEKEVENTREG(WEEKEVENTREG_77_80)) {
            // The player has heard the Goron Shrine cheer as a Goron at least once.
            return 0xDDE; // Come back after entering the race
        }

        // The player has never heard the Goron Shrine cheer as a Goron.
        return 0xDCD; // I've been waiting impatiently for you
    }

    // The player is talking to the elder in Goron Shrine as a non-Goron.
    return 0xDCB; // Welcome to spring
}

void EnJg_CheckIfTalkingToPlayerAndHandleFreezeTimer(EnJg* self, PlayState* play) {
    s16 endFrame = FUN_00240c08(&self->skelAnime, sEnJgAnimationInfo[self->animIndex].animation);

    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->flags |= FLAG_LOOKING_AT_PLAYER;
        self->actor.speed = 0.0f;

        if (self->textId == 0xDAC) {
            self->action = EN_JG_ACTION_FIRST_THAW;
        } else if (self->textId == 0xDAE) {
            SET_WEEKEVENTREG(WEEKEVENTREG_24_20);
        } else if (self->textId == 0xDB6) {
            SET_WEEKEVENTREG(WEEKEVENTREG_24_10);
        }

        Message_StartTextbox(play, self->textId, &self->actor);
        self->actionFunc = FUN_00322a4c;
    } else {
        if ((self->actor.xzDistToPlayer < 100.0f) || self->actor.isLockedOn) {
            Actor_OfferTalkNearColChkInfoCylinder(&self->actor, play);
            if (self->action == EN_JG_ACTION_FIRST_THAW) {
                self->textId = EnJg_GetStartingConversationTextId(self, play);
            }
        }

        self->freezeTimer--;
        if ((self->freezeTimer <= 0) && FUN_0022dc60(&self->skelAnime, endFrame, 2.0f / 3)) {
            self->animIndex = EN_JG_ANIM_FROZEN_START;
            SubS_ChangeAnimationByInfoS(&self->skelAnime, sEnJgAnimationInfo, self->animIndex);
            Audio_PlaySfx_AtPos(&sEnJgSfxPos, NA_SE_EV_FREEZE_S);
            self->actionFunc = EnJg_Freeze;
        }
    }
}
#endif
}
