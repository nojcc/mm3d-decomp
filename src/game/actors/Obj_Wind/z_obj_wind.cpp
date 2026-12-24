/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Obj_Wind/z_obj_wind.c. FUN_003b4b7c, mm's ObjWind_Destroy by the destroy slot of
 * the actor's profile (0x68CF14). mm's is empty; MM3D's frees the model. */
#include "game/actors/Obj_Wind/z_obj_wind.h"

extern "C" {

void FUN_003b4b7c(Actor* thisx, PlayState* play) {
    ObjWind* self = (ObjWind*)thisx;

    func_0048E654(&self->model);
}
}
