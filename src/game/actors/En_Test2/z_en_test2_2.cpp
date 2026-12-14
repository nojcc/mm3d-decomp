/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Test2/z_en_test2.c.
 * EnTest2_UpdateForLens in its own unit, so the store of it in z_en_test2.cpp stays a store. */
#include "game/actors/En_Test2/z_en_test2.h"

extern "C" {

#define LENS_MASK_ACTIVE_SIZE 100

void EnTest2_UpdateForLens(Actor* thisx, PlayState* play) {
    if (play->actorCtx.lensMaskSize == LENS_MASK_ACTIVE_SIZE) {
        thisx->flags |= ACTOR_FLAG_REACT_TO_LENS;
    } else {
        thisx->flags &= ~ACTOR_FLAG_REACT_TO_LENS;
    }
}
}
