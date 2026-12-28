/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Talk/z_en_talk.c.
 * FUN_0056ad84 (0x56AD84) is mm's func_80BDE090 without its isLockedOn test: offers to talk while the player is near
 * and facing it. FUN_005676b0 (0x5676B0) is mm's func_80BDE058, unchanged: once the textbox closes, goes back to
 * FUN_0056ad84. */
#include "game/actors/En_Talk/z_en_talk.h"

extern "C" {

void FUN_0056ad84(EnTalk* self, PlayState* play) {
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->actionFunc = FUN_005676b0;
        return;
    }
    if ((self->actor.xzDistToPlayer < 40.0f) && Player_IsFacingActor(&self->actor, 0x3000, play)) {
        Actor_OfferTalk(&self->actor, play, 120.0f);
    }
}

void FUN_005676b0(EnTalk* self, PlayState* play) {
    if (Actor_TextboxIsClosing(&self->actor, play)) {
        self->actionFunc = FUN_0056ad84;
    }
}
}
