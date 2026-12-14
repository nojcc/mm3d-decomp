/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Demo_Effect/z_demo_effect.c.
 * DemoEffect_WaitForObject, in its own unit so DemoEffect_ShrinkLight stays as it is.
 * `this` is `self`. Once the object is loaded, the actor takes that slot, draw and action. */
#include "game/actors/Demo_Effect/z_demo_effect.h"

extern "C" {

void FUN_0058c260(DemoEffect* self, PlayState* play) {
    if (Object_IsLoaded(&play->objectCtx, self->initObjectSlot)) {
        self->actor.objectSlot = self->initObjectSlot;
        self->actor.draw = self->initDrawFunc;
        self->actionFunc = self->initActionFunc;
    }
}
}
