/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Jg/z_en_jg.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d; EnJg_GoronShrineIdle inlines
 * EnJg_GetStartingConversationTextId, static here. */
#include "game/actors/En_Jg/z_en_jg.h"

extern "C" {

#define FLAG_LOOKING_AT_PLAYER (1 << 2)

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

void EnJg_GoronShrineIdle(EnJg* self, PlayState* play) {
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->flags |= FLAG_LOOKING_AT_PLAYER;
        Message_StartTextbox(play, self->textId, &self->actor);
        self->actionFunc = EnJg_GoronShrineTalk;
    } else if ((self->actor.xzDistToPlayer < 100.0f) || self->actor.isLockedOn) {
        Actor_OfferTalkNearColChkInfoCylinder(&self->actor, play);
        self->textId = EnJg_GetStartingConversationTextId(self, play);
    }
}
}
