/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Baba/z_en_baba.c.
 * EnBaba_HandleConversation, as mm's but for `this`, which is `self`. In a file of its own: z_en_baba.cpp calls it.
 * MM3D's notebook events, with a third argument, -1: 263 on both paths without the bomb bag at night (0x29C9D0,
 * 0x29C9F4), 74 when the player already has the Blast Mask (0x29CBFC), and at the end 61, 74 and then 4 (0x29CB8C,
 * 0x29CB9C, 0x29CBAC). func_001F3D5C is mm's INV_CONTENT (0x29CBB8). */
#include "game/actors/En_Baba/z_en_baba.h"

extern "C" {

void EnBaba_HandleConversation(EnBaba* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    switch (self->textId) {
        case 0:
            if (self->stateFlags & BOMB_SHOP_LADY_STATE_AUTOTALK) {
                if (CHECK_WEEKEVENTREG(WEEKEVENTREG_RECOVERED_STOLEN_BOMB_BAG)) {
                    self->textId = 0x2A34;
                    break;
                }

                if (CHECK_WEEKEVENTREG(WEEKEVENTREG_SAKON_DEAD)) {
                    self->stateFlags |= BOMB_SHOP_LADY_STATE_END_CONVERSATION;
                    self->textId = 0x2A33;
                    Message_BombersNotebookQueueEvent(play, 263, -1);
                    break;
                }

                self->stateFlags |= BOMB_SHOP_LADY_STATE_END_CONVERSATION;
                self->textId = 0x2A32;
                Message_BombersNotebookQueueEvent(play, 263, -1);
                break;
            }

            if (player->transformation == PLAYER_FORM_DEKU) {
                if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_79_20)) {
                    SET_WEEKEVENTREG(WEEKEVENTREG_79_20);
                    self->stateFlags |= BOMB_SHOP_LADY_STATE_END_CONVERSATION;
                    self->textId = 0x2A37;
                    break;
                } else {
                    self->stateFlags |= BOMB_SHOP_LADY_STATE_END_CONVERSATION;
                    self->textId = 0x2A38;
                }
                break;
            }

            if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_RECOVERED_STOLEN_BOMB_BAG)) {
                if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_73_01)) {
                    self->textId = 0x660;
                    break;
                }
                self->textId = 0x662;
                break;
            }

            if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_73_02)) {
                self->textId = 0x65A;
                break;
            }

            self->textId = 0x65E;
            break;

        case 0x660:
            Actor_ChangeFocus(&self->actor, play, &self->bombShopkeeper->actor);
            self->textId = 0x661;
            break;

        case 0x661:
            Actor_ChangeFocus(&self->bombShopkeeper->actor, play, &self->actor);
            self->textId = 0x662;
            break;

        case 0x662:
            Actor_ChangeFocus(&self->actor, play, &self->bombShopkeeper->actor);
            self->textId = 0x663;
            SET_WEEKEVENTREG(WEEKEVENTREG_73_01);
            self->stateFlags |= BOMB_SHOP_LADY_STATE_END_CONVERSATION;
            break;

        case 0x65A:
            Actor_ChangeFocus(&self->actor, play, &self->bombShopkeeper->actor);
            self->textId = 0x65B;
            break;

        case 0x65B:
            Actor_ChangeFocus(&self->bombShopkeeper->actor, play, &self->actor);
            self->textId = 0x65C;
            break;

        case 0x65C:
            Actor_ChangeFocus(&self->actor, play, &self->bombShopkeeper->actor);
            self->textId = 0x65D;
            SET_WEEKEVENTREG(WEEKEVENTREG_73_02);
            self->stateFlags |= BOMB_SHOP_LADY_STATE_END_CONVERSATION;
            break;

        case 0x65E:
            Actor_ChangeFocus(&self->actor, play, &self->bombShopkeeper->actor);
            self->textId = 0x65F;
            self->stateFlags |= BOMB_SHOP_LADY_STATE_END_CONVERSATION;
            break;

        case 0x2A34:
            if (func_001F3D5C(ITEM_MASK_BLAST) == ITEM_MASK_BLAST) {
                self->stateFlags |= BOMB_SHOP_LADY_STATE_END_CONVERSATION;
                self->textId = 0x2A36;
                Message_BombersNotebookQueueEvent(play, 74, -1);
                break;
            }
            self->stateFlags |= BOMB_SHOP_LADY_STATE_GIVE_BLAST_MASK;
            self->textId = 0x2A35;
            break;

        case 0x2A35:
            self->stateFlags |= BOMB_SHOP_LADY_STATE_END_CONVERSATION;
            self->textId = 0x2A36;
            break;

        case 0x2A30:
        case 0x2A31:
            self->stateFlags |= BOMB_SHOP_LADY_STATE_END_CONVERSATION;
            break;

        default:
            break;
    }

    Message_StartTextbox(play, self->textId, &self->actor);
    if (self->stateFlags & BOMB_SHOP_LADY_STATE_END_CONVERSATION) {
        if (self->stateFlags & BOMB_SHOP_LADY_STATE_GAVE_BLAST_MASK) {
            self->stateFlags &= ~BOMB_SHOP_LADY_STATE_GAVE_BLAST_MASK;
            Message_BombersNotebookQueueEvent(play, 61, -1);
            Message_BombersNotebookQueueEvent(play, 74, -1);
        }
        Message_BombersNotebookQueueEvent(play, 4, -1);
    }
}
}
