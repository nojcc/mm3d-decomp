/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Hgo/z_en_hgo.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d. EnHgo_SetupDialogueHandler is
 * static and inlined into EnHgo_Talk.
 */
#include "game/actors/En_Hgo/z_en_hgo.h"

extern "C" {

static void EnHgo_SetupDialogueHandler(EnHgo* self) {
    self->actionFunc = EnHgo_DefaultDialogueHandler;
}

void EnHgo_Talk(EnHgo* self, PlayState* play) {
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        if (Player_GetMask(play) == PLAYER_MASK_GIBDO) {
            if (!(self->talkFlags & TALK_FLAG_HAS_SPOKEN_WITH_GIBDO_MASK)) {
                self->talkFlags |= TALK_FLAG_HAS_SPOKEN_WITH_GIBDO_MASK;
                Message_StartTextbox(play, 0x15A5, &self->actor);
                self->textId = 0x15A5; // That mask is a gibdo

            } else {
                Message_StartTextbox(play, 0x15A7, &self->actor);
                self->textId = 0x15A7; // can I research that mask
            }
        } else if (GET_PLAYER_FORM == PLAYER_FORM_HUMAN) {
            if (!(self->talkFlags & TALK_FLAG_HAS_SPOKEN_WITH_HUMAN)) {
                self->talkFlags |= TALK_FLAG_HAS_SPOKEN_WITH_HUMAN;
                Message_StartTextbox(play, 0x158F, &self->actor);
                self->textId = 0x158F; // Isn't this a fairy
            } else {
                Message_StartTextbox(play, 0x1593, &self->actor);
                self->textId = 0x1593; // Never seen a fairy this lively
            }
        } else {
            if (!(self->talkFlags & TALK_FLAG_HAS_SPOKEN_WITH_OTHER_MASK_FORM)) {
                self->talkFlags |= TALK_FLAG_HAS_SPOKEN_WITH_OTHER_MASK_FORM;
                Message_StartTextbox(play, 0x1595, &self->actor);
                self->textId = 0x1595; // ghost radar is reacting
            } else {
                Message_StartTextbox(play, 0x1598, &self->actor);
                self->textId = 0x1598; // you seem to be similar to a ghost
            }
        }
        EnHgo_SetupDialogueHandler(self);
    } else {
        Actor_OfferTalk(&self->actor, play, 100.0f);
    }
}

} // extern "C"
