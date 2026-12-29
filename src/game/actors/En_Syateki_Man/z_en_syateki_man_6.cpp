/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Syateki_Man/z_en_syateki_man.c.
 * EnSyatekiMan_Swamp_SetupGiveReward (0x3EA26C), which EnSyatekiMan_Swamp_Talk sets and calls (0x30E224).
 * `this` is `self`. MM3D's differences from mm, all in the branch where the actor has a parent:
 * - the item id of the reward is worked out first, by the same tests as the offer below (0x3EA2A8-0x3EA2F4);
 * - two notebook events, 0x6C and 0x6D, or 0x6E and 0x6F once flag 106_0x20 is set and the score reaches the heart
 *   piece's (0x3EA2F8-0x3EA358);
 * - then notebook event 0x15 with that item id (0x3EA35C-0x3EA368).
 * mm's GI_RUPEE_PURPLE is written 0x05 in both branches (0x3EA2F4, 0x3EA430): this repository's GI_RUPEE_PURPLE is
 * 0xBA. */
#include "game/actors/En_Syateki_Man/z_en_syateki_man.h"

extern "C" {

void EnSyatekiMan_Swamp_SetupGiveReward(EnSyatekiMan* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (Actor_HasParent(&self->actor, play)) {
        s16 getItemId;

        if ((GET_CUR_UPG_VALUE(UPGRADE_QUIVER) < 3) &&
            !CHECK_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_SWAMP_SHOOTING_GALLERY_QUIVER_UPGRADE)) {
            getItemId = GI_QUIVER_30 + GET_CUR_UPG_VALUE(UPGRADE_QUIVER);
        } else if (self->score < SG_SWAMP_HEART_PIECE_SCORE) {
            getItemId = GI_RUPEE_RED;
        } else if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_SWAMP_SHOOTING_GALLERY_HEART_PIECE)) {
            getItemId = GI_HEART_PIECE;
        } else {
            getItemId = 0x05;
        }

        if (!CHECK_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(106, 0x20)) || (self->score < SG_SWAMP_HEART_PIECE_SCORE)) {
            Message_BombersNotebookQueueEvent(play, 0x6C, -1);
            Message_BombersNotebookQueueEvent(play, 0x6D, -1);
        } else {
            Message_BombersNotebookQueueEvent(play, 0x6E, -1);
            Message_BombersNotebookQueueEvent(play, 0x6F, -1);
        }
        Message_BombersNotebookQueueEvent(play, 0x15, getItemId);

        if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_SWAMP_SHOOTING_GALLERY_QUIVER_UPGRADE)) {
            SET_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_SWAMP_SHOOTING_GALLERY_QUIVER_UPGRADE);
        } else if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_SWAMP_SHOOTING_GALLERY_HEART_PIECE) &&
                   (self->score >= SG_SWAMP_HEART_PIECE_SCORE)) {
            SET_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_SWAMP_SHOOTING_GALLERY_HEART_PIECE);
        }

        self->actor.parent = NULL;
        self->actionFunc = EnSyatekiMan_Swamp_GiveReward;
    } else {
        if ((GET_CUR_UPG_VALUE(UPGRADE_QUIVER) < 3) &&
            !CHECK_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_SWAMP_SHOOTING_GALLERY_QUIVER_UPGRADE)) {
            Actor_OfferGetItem(&self->actor, play, GI_QUIVER_30 + GET_CUR_UPG_VALUE(UPGRADE_QUIVER), 500.0f, 100.0f);
        } else if (self->score < SG_SWAMP_HEART_PIECE_SCORE) {
            Actor_OfferGetItem(&self->actor, play, GI_RUPEE_RED, 500.0f, 100.0f);
        } else if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_SWAMP_SHOOTING_GALLERY_HEART_PIECE)) {
            Actor_OfferGetItem(&self->actor, play, GI_HEART_PIECE, 500.0f, 100.0f);
        } else {
            Actor_OfferGetItem(&self->actor, play, 0x05, 500.0f, 100.0f);
        }

        player->actor.shape.rot.y = -0x8000;
        player->actor.velocity.z = 0.0f;
        player->actor.velocity.x = 0.0f;
        player->actor.world.rot.y = player->actor.shape.rot.y;
    }
}
}
