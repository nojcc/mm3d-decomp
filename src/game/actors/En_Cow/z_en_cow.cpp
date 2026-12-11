/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Cow/z_en_cow.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d. */
#include "game/actors/En_Cow/z_en_cow.h"

extern "C" {

void EnCow_CheckForEmptyBottle(EnCow* self, PlayState* play) {
    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        if (Inventory_HasEmptyBottle()) {
            Message_ContinueTextbox(play, 0x32C9); // Text to give milk.
            self->actionFunc = EnCow_GiveMilk;
        } else {
            Message_ContinueTextbox(play, 0x32CA); // Text if you don't have an empty bottle.
            self->actionFunc = EnCow_TalkEnd;
        }
    }
}

void EnCow_GiveMilkWait(EnCow* self, PlayState* play) {
    if (Actor_HasParent(&self->actor, play)) {
        self->actor.parent = NULL;
        self->actionFunc = EnCow_GiveMilkEnd;
    } else {
        Actor_OfferGetItem(&self->actor, play, GI_MILK, 10000.0f, 100.0f);
    }
}

void EnCow_GiveMilk(EnCow* self, PlayState* play) {
    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        self->actor.flags &= ~ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
        Message_CloseTextbox(play);
        self->actionFunc = EnCow_GiveMilkWait;
        Actor_OfferGetItem(&self->actor, play, GI_MILK, 10000.0f, 100.0f);
    }
}

void EnCow_Talk(EnCow* self, PlayState* play) {
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        if (self->actor.textId == 0x32C8) { // Text to give milk after playing Epona's Song.
            self->actionFunc = EnCow_CheckForEmptyBottle;
        } else if (self->actor.textId == 0x32C9) { // Text to give milk.
            self->actionFunc = EnCow_GiveMilk;
        } else {
            self->actionFunc = EnCow_TalkEnd;
        }
    } else {
        self->actor.flags |= ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
        Actor_OfferTalk(&self->actor, play, 170.0f);
        self->actor.textId = 0x32C8; //! @bug textId is reset to this no matter the intial value
    }

    EnCow_UpdateAnimation(self, play);
}
}
