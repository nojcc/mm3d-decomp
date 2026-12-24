/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Eff_Lastday/z_eff_lastday.c. FUN_0041f83c, mm's EffLastday_Destroy by the destroy
 * slot of the actor's profile (0x66C32C). mm's is empty; MM3D's frees the model. */
#include "game/actors/Eff_Lastday/z_eff_lastday.h"

extern "C" {

void FUN_0041f83c(Actor* thisx, PlayState* play) {
    EffLastday* self = (EffLastday*)thisx;

    func_0048E654(&self->model);
}
}
