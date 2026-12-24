/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Scopecoin/z_en_scopecoin.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's destroy. */
#include "game/actors/En_Scopecoin/z_en_scopecoin.h"

extern "C" {

void EnScopecoin_CheckCollectible(EnScopecoin* self, PlayState* play) {
    if (Flags_GetCollectible(play, OBJMUPICT_GET_RUPEE_FLAG(&self->actor))) {
        Item_DropCollectible(play, &self->actor.world.pos, ITEM00_RUPEE_RED);
        Actor_Kill(&self->actor);
    }
}

// 0x45E168, mm's EnScopecoin_Destroy by the destroy slot of the actor's profile (0x682B74); mm's is empty, MM3D's frees
// the model.
void FUN_0045e168(Actor* thisx, PlayState* play) {
    EnScopecoin* self = (EnScopecoin*)thisx;

    func_0048E654(&self->model);
}
}
