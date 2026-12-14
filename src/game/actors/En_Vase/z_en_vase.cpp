/* armcc 5.04 b82 matched TU. */
/* EnVase_Draw. No zeldaret/mm file; the list names it from this decomp. The body is the crate draw's matrix
 * copy (ObjKibako2_Draw) with the model tested first. `this` is `self`. */
#include "game/actors/En_Vase/z_en_vase.h"

extern "C" {

void FUN_004c7334(Actor* thisx, PlayState* play) {
    EnVase* self = (EnVase*)thisx;
    MtxF mtx;

    FUN_001fe8a0(&mtx, &self->actor.modelMtx);
    if (self->model != NULL) {
        FUN_001fe898(self->model, &mtx);
        FUN_0020a898(self->model, 0);
    }
}
}
