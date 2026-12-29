/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Kgy/z_en_kgy.c.
 * func_80B41D64. `this` is `self`. MM3D's: with a cutscene it waits until the message closes (0x2CB450 to 0x2CB484),
 * then queues two of the notebook's events by the item and offers the item (0x2CB490 to 0x2CB550). */
#include "game/actors/En_Kgy/z_en_kgy.h"

extern "C" {

#ifdef NON_MATCHING
// 15 words off: the registers of the actor and of the actor plus 0xA00 are the other way round (0x2CB43C).
void func_80B41D64(EnKgy* self, PlayState* play) {
    SkelAnime_Update(&self->skelAnime);

    if (FUN_001c4e2c(MessageMgr_Get()->window, &play->msgCtx) != TEXT_STATE_CLOSING) {
        if (self->csIdIndex != -1) {
            return;
        }
    } else if (self->csIdIndex != -1) {
        if (self->getItemId == 57) {
            Message_BombersNotebookQueueEvent(play, 180, -1);
            Message_BombersNotebookQueueEvent(play, 181, 57);
        } else {
            Message_BombersNotebookQueueEvent(play, 178, -1);
            Message_BombersNotebookQueueEvent(play, 179, 56);
        }
        func_80B413C8(self);
        Actor_OfferGetItem(&self->actor, play, self->getItemId, 2000.0f, 1000.0f);
    }

    if (Actor_HasParent(&self->actor, play)) {
        self->actionFunc = func_80B41CBC;
        self->actor.flags |= 0x10000;
        Actor_OfferTalkExchange(&self->actor, play, 1000.0f, 1000.0f, -1);
    } else {
        Actor_OfferGetItem(&self->actor, play, self->getItemId, 2000.0f, 1000.0f);
    }

    func_80B40EE8(self, play);
}
#endif
}
