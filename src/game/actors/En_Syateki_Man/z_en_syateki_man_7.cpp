/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Syateki_Man/z_en_syateki_man.c.
 * EnSyatekiMan_Town_SetupGiveReward (0x3E4FF8), which 0x2F5B90 sets and calls (0x2F6190). `this` is `self`. MM3D's
 * differences from mm, all in the branch where the actor has a parent:
 * - three notebook events by the tests of the offer below: 0x6A, 0x6B, and 0x14 with the item id of the quiver or the
 *   purple rupee, for text 0x407 (0x3E503C to 0x3E50EC), else 0xF4, 0xF5, and 0x14 with that of the heart piece or the
 *   huge rupee (0x3E50FC to 0x3E5190);
 * - unk_ACE is set with the heart piece, except on day 3 (0x3E5194 to 0x3E51BC).
 * mm's GI_RUPEE_PURPLE is written 0x05 in both branches (0x3E508C, 0x3E5220): this repository's GI_RUPEE_PURPLE is
 * 0xBA. */
#include "game/actors/En_Syateki_Man/z_en_syateki_man.h"

extern "C" {

void EnSyatekiMan_Town_SetupGiveReward(EnSyatekiMan* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (Actor_HasParent(&self->actor, play)) {
        if (self->prevTextId == 0x407) {
            if ((GET_CUR_UPG_VALUE(UPGRADE_QUIVER) < 3) &&
                !CHECK_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_TOWN_SHOOTING_GALLERY_QUIVER_UPGRADE)) {
                Message_BombersNotebookQueueEvent(play, 0x6A, -1);
                Message_BombersNotebookQueueEvent(play, 0x6B, -1);
                Message_BombersNotebookQueueEvent(play, 0x14, GI_QUIVER_30 + GET_CUR_UPG_VALUE(UPGRADE_QUIVER));
            } else {
                Message_BombersNotebookQueueEvent(play, 0x6A, -1);
                Message_BombersNotebookQueueEvent(play, 0x6B, -1);
                Message_BombersNotebookQueueEvent(play, 0x14, 0x05);
            }
        } else if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_TOWN_SHOOTING_GALLERY_HEART_PIECE)) {
            Message_BombersNotebookQueueEvent(play, 0xF4, -1);
            Message_BombersNotebookQueueEvent(play, 0xF5, -1);
            Message_BombersNotebookQueueEvent(play, 0x14, GI_HEART_PIECE);

            if (CURRENT_DAY != 3) {
                self->unk_ACE = true;
            }
        } else {
            Message_BombersNotebookQueueEvent(play, 0xF4, -1);
            Message_BombersNotebookQueueEvent(play, 0xF5, -1);
            Message_BombersNotebookQueueEvent(play, 0x14, GI_RUPEE_HUGE);
        }

        if (self->prevTextId == 0x407) {
            if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_TOWN_SHOOTING_GALLERY_QUIVER_UPGRADE)) {
                SET_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_TOWN_SHOOTING_GALLERY_QUIVER_UPGRADE);
            }
        }

        if ((self->prevTextId == 0x405) || (self->prevTextId == 0x406)) {
            if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_TOWN_SHOOTING_GALLERY_HEART_PIECE)) {
                SET_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_TOWN_SHOOTING_GALLERY_HEART_PIECE);
            }
        }

        self->actor.parent = NULL;
        self->actionFunc = FUN_0048fbfc;
    } else {
        if (self->prevTextId == 0x407) {
            if ((GET_CUR_UPG_VALUE(UPGRADE_QUIVER) < 3) &&
                !CHECK_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_TOWN_SHOOTING_GALLERY_QUIVER_UPGRADE)) {
                Actor_OfferGetItem(&self->actor, play, GI_QUIVER_30 + GET_CUR_UPG_VALUE(UPGRADE_QUIVER), 500.0f,
                                   100.0f);
            } else {
                Actor_OfferGetItem(&self->actor, play, 0x05, 500.0f, 100.0f);
            }
        } else if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_TOWN_SHOOTING_GALLERY_HEART_PIECE)) {
            Actor_OfferGetItem(&self->actor, play, GI_HEART_PIECE, 500.0f, 100.0f);
        } else {
            Actor_OfferGetItem(&self->actor, play, GI_RUPEE_HUGE, 500.0f, 100.0f);
        }

        player->actor.shape.rot.y = -0x8000;
        player->actor.velocity.z = 0.0f;
        player->actor.velocity.x = 0.0f;
        player->actor.world.rot.y = player->actor.shape.rot.y;
    }
}
}
