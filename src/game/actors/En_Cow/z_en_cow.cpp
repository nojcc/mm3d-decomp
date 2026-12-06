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
}
