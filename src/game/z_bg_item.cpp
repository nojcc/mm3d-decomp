/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_bg_item.c.
 * Function bodies unchanged; DynaPolyActor_SetPlayerAbove is static here because MM3D inlines it into
 * DynaPoly_SetPlayerAbove. */
#include "global.h"

extern "C" {

static void DynaPolyActor_SetPlayerAbove(DynaPolyActor* dynaActor) {
    dynaActor->interactFlags |= DYNA_INTERACT_PLAYER_ABOVE;
}

void DynaPoly_SetPlayerAbove(CollisionContext* colCtx, s32 bgId) {
    DynaPolyActor* dynaActor = DynaPoly_GetActor(colCtx, bgId);

    if (dynaActor != NULL) {
        DynaPolyActor_SetPlayerAbove(dynaActor);
    }
}
}
