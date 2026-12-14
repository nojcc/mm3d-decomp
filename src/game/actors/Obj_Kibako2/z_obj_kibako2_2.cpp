/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Obj_Kibako2/z_obj_kibako2.c.
 * ObjKibako2_Draw, in its own unit so the NON_MATCHING functions in z_obj_kibako2.cpp stay out of this
 * compile. `this` is `self`. The model is drawn from a copy of the actor's matrix. */
#include "game/actors/Obj_Kibako2/z_obj_kibako2.h"

extern "C" {

void ObjKibako2_Draw(Actor* thisx, PlayState* play) {
    ObjKibako2* self = (ObjKibako2*)thisx;
    MtxF mtx;

    FUN_001fe8a0(&mtx, &self->dyna.actor.modelMtx);
    FUN_001fe898(self->model, &mtx);
    FUN_0020a898(self->model, 0);
}
}
