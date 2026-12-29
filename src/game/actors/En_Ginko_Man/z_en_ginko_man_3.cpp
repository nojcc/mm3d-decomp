/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Ginko_Man/z_en_ginko_man.c.
 * EnGinkoMan_BankAward (0x45905C), which EnGinkoMan_Dialogue sets and calls (0x426D98). EnGinkoMan_SetupBankAward2 is
 * static here: the game inlines it (0x459094). `this` is `self`. MM3D adds two notebook events where the actor has a
 * parent: 100, and 101 with the item id of the wallet or the blue rupee, for text 0x45B (0x45909C to 0x459108), or 102,
 * and 103 with that of the heart piece or the blue rupee, for text 0x45D (0x45910C to 0x459160). */
#include "game/actors/En_Ginko_Man/z_en_ginko_man.h"

extern "C" {

static void EnGinkoMan_SetupBankAward2(EnGinkoMan* self) {
    self->actionFunc = EnGinkoMan_BankAward2;
}

void EnGinkoMan_BankAward(EnGinkoMan* self, PlayState* play) {
    if (Actor_HasParent(&self->actor, play)) {
        self->actor.parent = NULL;
        EnGinkoMan_SetupBankAward2(self);

        if (self->curTextId == 0x45B) {
            if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_BANK_WALLET_UPGRADE)) {
                Message_BombersNotebookQueueEvent(play, 100, -1);
                Message_BombersNotebookQueueEvent(play, 101, GI_WALLET_ADULT + GET_CUR_UPG_VALUE(UPGRADE_WALLET));
            } else {
                Message_BombersNotebookQueueEvent(play, 100, -1);
                Message_BombersNotebookQueueEvent(play, 101, GI_RUPEE_BLUE);
            }
        } else if (self->curTextId == 0x45D) {
            if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_BANK_HEART_PIECE)) {
                Message_BombersNotebookQueueEvent(play, 102, -1);
                Message_BombersNotebookQueueEvent(play, 103, GI_HEART_PIECE);
            } else {
                Message_BombersNotebookQueueEvent(play, 102, -1);
                Message_BombersNotebookQueueEvent(play, 103, GI_RUPEE_BLUE);
            }
        }
    } else if (self->curTextId == 0x45B) {
        if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_BANK_WALLET_UPGRADE)) {
            Actor_OfferGetItem(&self->actor, play, GI_WALLET_ADULT + GET_CUR_UPG_VALUE(UPGRADE_WALLET), 500.0f, 100.0f);
        } else {
            Actor_OfferGetItem(&self->actor, play, GI_RUPEE_BLUE, 500.0f, 100.0f);
        }
    } else if (self->curTextId == 0x45C) {
        Actor_OfferGetItem(&self->actor, play, GI_RUPEE_BLUE, 500.0f, 100.0f);
    } else if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_BANK_HEART_PIECE)) {
        Actor_OfferGetItem(&self->actor, play, GI_HEART_PIECE, 500.0f, 100.0f);
    } else {
        Actor_OfferGetItem(&self->actor, play, GI_RUPEE_BLUE, 500.0f, 100.0f);
    }
}
}
