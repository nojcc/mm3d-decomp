/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Fr/z_en_fr.c. FUN_0052d218, mm's EnFr_Destroy by the destroy slot of the actor's
 * profile (0x675D48). mm's is empty; MM3D's frees the model. */
#include "game/actors/En_Fr/z_en_fr.h"

extern "C" {

void FUN_0052d218(Actor* thisx, PlayState* play) {
    EnFr* self = (EnFr*)thisx;

    func_0048E654(&self->model);
}
}
