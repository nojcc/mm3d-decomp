/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Lift_Nuts/z_en_lift_nuts.c.
 * EnLiftNuts_Hide, in its own unit so the matched functions in the other units stay as they are.
 * `this` is `self`. The frame check is FUN_004cfac0(skel, 5.0f, 2/3), mm's Animation_OnFrame(skel, 5.0f). */
#include "game/actors/En_Lift_Nuts/z_en_lift_nuts.h"

extern "C" {

void EnLiftNuts_Hide(EnLiftNuts* self, PlayState* play) {
    if (FUN_004cfac0(&self->skelAnime, 5.0f, 2.0f / 3)) {
        EnLiftNuts_SpawnDust(self, play);
    }
}
}
