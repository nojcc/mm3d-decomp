/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bal/z_en_bal.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: mm's file-level
 * sGetItemPending is PlayState.unk_F064, and mm's PictoActor is the actor (self->actor for mm's this->picto.actor).
 * EnBal_SetupThankYou is static (MM3D inlines it); mapGetItemId is an s32 (mm: GetItemId), the type Actor_OfferGetItem
 * takes here. */
#include "game/actors/En_Bal/z_en_bal.h"

extern "C" {

static void EnBal_SetupThankYou(EnBal* self) {
    self->actionFunc = EnBal_ThankYou;
}

void EnBal_OfferGetItem(EnBal* self, PlayState* play) {
    s32 mapGetItemId;

    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        Message_CloseTextbox(play);
        play->unk_F064 = true;
    }

    if ((play->unk_F064 == true) && Actor_HasParent(&self->actor, play)) {
        self->actor.parent = NULL;
        EnBal_SetupThankYou(self);
        play->unk_F064 = false;
    } else {
        switch (self->purchaseMapId) {
            case TINGLE_MAP_CLOCK_TOWN:
                mapGetItemId = GI_TINGLE_MAP_CLOCK_TOWN;
                break;

            case TINGLE_MAP_WOODFALL:
                mapGetItemId = GI_TINGLE_MAP_WOODFALL;
                break;

            case TINGLE_MAP_SNOWHEAD:
                mapGetItemId = GI_TINGLE_MAP_SNOWHEAD;
                break;

            case TINGLE_MAP_ROMANI_RANCH:
                mapGetItemId = GI_TINGLE_MAP_ROMANI_RANCH;
                break;

            case TINGLE_MAP_GREAT_BAY:
                mapGetItemId = GI_TINGLE_MAP_GREAT_BAY;
                break;

            case TINGLE_MAP_STONE_TOWER:
                mapGetItemId = GI_TINGLE_MAP_STONE_TOWER;
                break;

            default:
                mapGetItemId = GI_TINGLE_MAP_CLOCK_TOWN;
                break;
        }
        Actor_OfferGetItem(&self->actor, play, mapGetItemId, 500.0f, 100.0f);
    }
}
}
