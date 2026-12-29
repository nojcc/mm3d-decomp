/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Warp_Tag/z_en_warp_tag.c.
 * EnWarpTag_Draw. MM3D draws the actor's model at its modelMtx (0x48344C, 0x48345C), in place of mm's display list. */
#include "game/actors/En_Warp_Tag/z_en_warp_tag.h"

extern "C" {

#ifdef NON_MATCHING
// About 3 words off: the game loads the model through a second register (0x48343C).
void EnWarpTag_Draw(Actor* thisx, PlayState* play) {
    EnWarptag* self = (EnWarptag*)thisx;

    FUN_001fe898(self->model, &self->dyna.actor.modelMtx);
    FUN_0020a898(self->model, 0);
}
#endif
}
