/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bomjima/z_en_bomjima.c.
 * func_80BFE32C is NON_MATCHING: see the comment on it. `this` is `self`. */
#include "game/actors/En_Bombers2/z_en_bombers2.h"
#include "game/actors/En_Bomjima/z_en_bomjima.h"

extern "C" {

#ifdef NON_MATCHING
// MM3D's: a human always gets 0x719 (0x37E328), and a Deku who has entered the code without an ocarina 0x75F (0x37E370
// to 0x37E390). About 17 words off: the game shares the store of case 2 (0x37E3C8), where mm's early return makes two.
void func_80BFE32C(EnBomjima* self, PlayState* play, s32 arg2) {
    Player* player = GET_PLAYER(play);

    self->unk_2CA = arg2;
    if (player->transformation == PLAYER_FORM_GORON) {
        self->unk_2C8 = 1;
    }
    if (player->transformation == PLAYER_FORM_ZORA) {
        self->unk_2C8 = 2;
    }

    switch (self->unk_2CA) {
        case 0:
            if (player->transformation == PLAYER_FORM_DEKU) {
                self->actor.textId = 0x759;
                if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_73_20)) {
                    self->actor.textId = 0x708;
                }
                if (CHECK_WEEKEVENTREG(WEEKEVENTREG_ENTERED_BOMBERS_CODE) &&
                    (Inventory_GetSlotItem(SLOT_OCARINA) == ITEM_NONE)) {
                    self->actor.textId = 0x75F;
                }
            } else if (player->transformation == PLAYER_FORM_HUMAN) {
                self->actor.textId = 0x719;
            } else if ((self->unk_2C8 == 1) || (self->unk_2C8 == 2)) {
                self->actor.textId = D_80C00A44[self->unk_2C8];
            }
            break;

        case 1:
            self->actor.textId = D_80C00A4C[self->unk_2C8];
            break;

        case 2:
            if (player->transformation == PLAYER_FORM_DEKU) {
                self->actor.textId = D_80C00A54[self->unk_2C8];
                return;
            }
            self->actor.textId = D_80C00A70[self->unk_2C8];
            break;

        case 3:
            self->actor.textId = D_80C00A8C[self->unk_2C8];
            break;

        default:
            break;
    }
}
#endif
}
