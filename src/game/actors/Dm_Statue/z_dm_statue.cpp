/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Dm_Statue/z_dm_statue.c. FUN_003c8200, mm's DmStatue_Destroy by the destroy slot
 * of the actor's profile (0x669F40). mm's is empty; MM3D's frees the model. */
#include "game/actors/Dm_Statue/z_dm_statue.h"

extern "C" {

void FUN_003c8200(Actor* thisx, PlayState* play) {
    DmStatue* self = (DmStatue*)thisx;

    func_0048E654(&self->model);
}
}
