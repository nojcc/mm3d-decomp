/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Obj_Hana/z_obj_hana.c. FUN_003b31f4, mm's ObjHana_Destroy by the destroy slot of
 * the actor's profile (0x68ACBC). mm's is empty; MM3D's frees the model. */
#include "game/actors/Obj_Hana/z_obj_hana.h"

extern "C" {

void FUN_003b31f4(Actor* thisx, PlayState* play) {
    ObjHana* self = (ObjHana*)thisx;

    func_0048E654(&self->model);
}
}
