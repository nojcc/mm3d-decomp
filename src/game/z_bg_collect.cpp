/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_bg_collect.c.
 * Function body unchanged. */
#include "global.h"

extern "C" {

void DynaPolyActor_AttachCarriedActor(CollisionContext* colCtx, Actor* carriedActor, s32 bgId) {
    struct DynaPolyActor* dynaActor;

    if (!DynaPoly_IsBgIdBgActor(bgId)) {
        return;
    }

    dynaActor = DynaPoly_GetActor(colCtx, bgId);
    if (dynaActor != NULL) {
        DynaPolyActor_SetActorOnTop(dynaActor);

        if (CHECK_FLAG_ALL(carriedActor->flags, ACTOR_FLAG_CAN_PRESS_SWITCHES)) {
            DynaPolyActor_SetSwitchPressed(dynaActor);
        }
        if (CHECK_FLAG_ALL(carriedActor->flags, ACTOR_FLAG_CAN_PRESS_HEAVY_SWITCHES)) {
            DynaPolyActor_SetHeavySwitchPressed(dynaActor);
        }
    }
}
}
