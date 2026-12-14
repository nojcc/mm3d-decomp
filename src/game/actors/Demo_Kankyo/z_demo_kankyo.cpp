/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Demo_Kankyo/z_demo_kankyo.c.
 * DemoKakyo_GiantObjectCheck. `this` is `self`. Once the object is loaded the action is FUN_00530784
 * and the check tails into FUN_004f8e8c. */
#include "game/actors/Demo_Kankyo/z_demo_kankyo.h"

extern "C" {

void DemoKakyo_GiantObjectCheck(DemoKankyo* self, PlayState* play) {
    if (Object_IsLoaded(&play->objectCtx, self->objectSlot)) {
        self->isSafeToDrawGiants = true;
        self->actor.objectSlot = self->objectSlot;
        self->actionFunc = FUN_00530784;
        FUN_004f8e8c(self, play);
    }
}
}
