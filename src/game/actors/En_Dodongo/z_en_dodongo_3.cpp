/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Dodongo/z_en_dodongo.c.
 * EnDodongo_Destroy, in its own unit so the statics in the other units stay inlined. `this` is `self`.
 * After the colliders it frees the skeleton. */
#include "game/actors/En_Dodongo/z_en_dodongo.h"

extern "C" {

void EnDodongo_Destroy(Actor* thisx, PlayState* play) {
    EnDodongo* self = (EnDodongo*)thisx;

    Effect_Destroy(play, self->unk_338);
    Collider_DestroyJntSph(play, &self->collider2);
    Collider_DestroyJntSph(play, &self->collider3);
    Collider_DestroyJntSph(play, &self->collider1);
    FUN_001fd148(&self->skelAnime);
}
}
