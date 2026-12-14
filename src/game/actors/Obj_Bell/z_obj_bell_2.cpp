/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Obj_Bell/z_obj_bell.c.
 * ObjBell_Destroy, in its own unit so func_80A35510 stays as it is. `this` is `self`.
 * MM3D frees one triangle collider and the model; mm frees two spheres. */
#include "game/actors/Obj_Bell/z_obj_bell.h"

extern "C" {

s32 Collider_DestroyTris(PlayState* play, ColliderTris* tris);

void FUN_003c473c(Actor* thisx, PlayState* play) {
    ObjBell* self = (ObjBell*)thisx;

    DynaPoly_DeleteBgActor(play, &play->colCtx.dyna, self->dyna.bgId);
    Collider_DestroyTris(play, &self->colliderTris);
    FUN_004d196c(self, &self->model, NULL);
}
}
