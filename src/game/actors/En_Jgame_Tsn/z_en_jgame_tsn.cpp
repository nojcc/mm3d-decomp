/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Jgame_Tsn/z_en_jgame_tsn.c.
 * EnJgameTsn_GiveReward. `this` is `self`. The heart piece is GI_HEART_PIECE and, once that week-event flag is
 * set, the prize is GI_RUPEE_PURPLE (0xBA, mm's 0x05). The after-reward setup is the action store.
 * EnJgameTsn_SetupTalk stores FUN_00429130 (mm's EnJgameTsn_Talk). */
#include "game/actors/En_Jgame_Tsn/z_en_jgame_tsn.h"

extern "C" {

void EnJgameTsn_GiveReward(EnJgameTsn* self, PlayState* play) {
    if (Actor_HasParent(&self->actor, play)) {
        if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_FISHERMANS_JUMPING_GAME_HEART_PIECE)) {
            SET_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_FISHERMANS_JUMPING_GAME_HEART_PIECE);
        }
        self->actionFunc = EnJgameTsn_AfterReward;
    } else if (CHECK_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_FISHERMANS_JUMPING_GAME_HEART_PIECE)) {
        Actor_OfferGetItem(&self->actor, play, GI_RUPEE_PURPLE, 500.0f, 100.0f);
    } else {
        Actor_OfferGetItem(&self->actor, play, GI_HEART_PIECE, 500.0f, 100.0f);
    }
}

void EnJgameTsn_SetupTalk(EnJgameTsn* self) {
    self->actionFunc = FUN_00429130;
}
}
