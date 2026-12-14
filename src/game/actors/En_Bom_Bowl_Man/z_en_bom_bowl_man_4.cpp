/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Bom_Bowl_Man/z_en_bom_bowl_man.c.
 * func_809C59A4, defined again here: z_en_bom_bowl_man.cpp keeps it static so the caller there inlines it,
 * and the game also has this entry. `this` is `self`. */
#include "game/actors/En_Bom_Bowl_Man/z_en_bom_bowl_man.h"

extern "C" {

void func_809C59A4(EnBomBowlMan* self, PlayState* play) {
    Actor_OfferGetItem(&self->actor, play, GI_BOMBERS_NOTEBOOK, 300.0f, 300.0f);
    self->unk_29C = 1;
    self->actionFunc = func_809C59F0;
}
}
