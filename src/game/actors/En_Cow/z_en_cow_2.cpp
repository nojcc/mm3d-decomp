/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Cow/z_en_cow.c.
 * EnCow_TalkEnd, in its own unit so the matched functions in z_en_cow.cpp are left alone. `this` is `self`.
 * While the text is TEXT_STATE_EVENT, MM3D calls FUN_0059c4f0 with the player and the actor's id, then
 * advances. */
#include "game/actors/En_Cow/z_en_cow.h"

extern "C" {

void FUN_0059c4f0(Player* player, s16 actorId); // 0x59C4F0
void EnCow_Idle(EnCow* self, PlayState* play);  // 0x588774

void EnCow_TalkEnd(EnCow* self, PlayState* play) {
    if (Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) {
        FUN_0059c4f0(GET_PLAYER(play), self->actor.id);
        if (Message_ShouldAdvance(play)) {
            self->actor.flags &= ~ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
            Message_CloseTextbox(play);
            self->actionFunc = EnCow_Idle;
        }
    }
}
}
