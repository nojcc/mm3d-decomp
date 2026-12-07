/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_bg_collect.c.
 * Function bodies unchanged but for DynaPolyActor_TransformCarriedActor's early returns, which return wasUpdated
 * (still false) where mm returns false, and DynaPolyActor_UpdateCarriedActorPos, which transforms the carried actor's
 * position in place. DynaPolyActor_UpdateCarriedActorRotY is static: MM3D inlines it into
 * DynaPolyActor_TransformCarriedActor and keeps no copy of its own. */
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

void DynaPolyActor_UpdateCarriedActorPos(CollisionContext* colCtx, s32 bgId, Actor* carriedActor) {
    MtxF prevTransform;
    MtxF prevTransformInv;
    MtxF curTransform;
    Vec3f tempPos;

    if (!DynaPoly_IsBgIdBgActor(bgId)) {
        return;
    }

    FUN_001e43a0(&prevTransform, colCtx->dyna.bgActors[bgId].prevTransform.scale.x,
                 colCtx->dyna.bgActors[bgId].prevTransform.scale.y, colCtx->dyna.bgActors[bgId].prevTransform.scale.z,
                 colCtx->dyna.bgActors[bgId].prevTransform.rot.x, colCtx->dyna.bgActors[bgId].prevTransform.rot.y,
                 colCtx->dyna.bgActors[bgId].prevTransform.rot.z, colCtx->dyna.bgActors[bgId].prevTransform.pos.x,
                 colCtx->dyna.bgActors[bgId].prevTransform.pos.y, colCtx->dyna.bgActors[bgId].prevTransform.pos.z);

    if (FUN_001f5684(&prevTransform, &prevTransformInv) == 2) {
        return;
    }

    FUN_001e43a0(&curTransform, colCtx->dyna.bgActors[bgId].curTransform.scale.x,
                 colCtx->dyna.bgActors[bgId].curTransform.scale.y, colCtx->dyna.bgActors[bgId].curTransform.scale.z,
                 colCtx->dyna.bgActors[bgId].curTransform.rot.x, colCtx->dyna.bgActors[bgId].curTransform.rot.y,
                 colCtx->dyna.bgActors[bgId].curTransform.rot.z, colCtx->dyna.bgActors[bgId].curTransform.pos.x,
                 colCtx->dyna.bgActors[bgId].curTransform.pos.y, colCtx->dyna.bgActors[bgId].curTransform.pos.z);

    FUN_0022452c(&prevTransformInv, &carriedActor->world.pos, &tempPos);
    FUN_0022452c(&curTransform, &tempPos, &carriedActor->world.pos);
}

static void DynaPolyActor_UpdateCarriedActorRotY(CollisionContext* colCtx, s32 bgId, Actor* carriedActor) {
    s16 rotY;

    if (!DynaPoly_IsBgIdBgActor(bgId)) {
        return;
    }

    rotY = colCtx->dyna.bgActors[bgId].curTransform.rot.y - colCtx->dyna.bgActors[bgId].prevTransform.rot.y;

    if (carriedActor->id == ACTOR_PLAYER) {
        ((Player*)carriedActor)->yaw += rotY;
    }

    carriedActor->shape.rot.y += rotY;
    carriedActor->world.rot.y += rotY;
}

u32 DynaPolyActor_TransformCarriedActor(CollisionContext* colCtx, s32 bgId, Actor* carriedActor) {
    u32 wasUpdated = false;
    DynaPolyActor* dynaActor;

    if (!DynaPoly_IsBgIdBgActor(bgId)) {
        return wasUpdated;
    }

    if ((colCtx->dyna.bgActorFlags[bgId] & BGACTOR_1) || !(colCtx->dyna.bgActorFlags[bgId] & BGACTOR_IN_USE)) {
        return wasUpdated;
    }

    dynaActor = DynaPoly_GetActor(colCtx, bgId);

    if (dynaActor == NULL) {
        return wasUpdated;
    }

    if (dynaActor->transformFlags & DYNA_TRANSFORM_POS) {
        DynaPolyActor_UpdateCarriedActorPos(colCtx, bgId, carriedActor);
        wasUpdated = true;
    }

    if (dynaActor->transformFlags & DYNA_TRANSFORM_ROT_Y) {
        DynaPolyActor_UpdateCarriedActorRotY(colCtx, bgId, carriedActor);
        wasUpdated = true;
    }

    return wasUpdated;
}
}
