/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Scopecoin/z_en_scopecoin.c.
 * Function body unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d. */
#include "game/actors/En_Scopecoin/z_en_scopecoin.h"

extern "C" {

void EnScopecoin_CheckCollectible(EnScopecoin* self, PlayState* play) {
    if (Flags_GetCollectible(play, OBJMUPICT_GET_RUPEE_FLAG(&self->actor))) {
        Item_DropCollectible(play, &self->actor.world.pos, ITEM00_RUPEE_RED);
        Actor_Kill(&self->actor);
    }
}
}
