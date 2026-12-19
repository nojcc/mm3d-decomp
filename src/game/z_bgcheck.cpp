/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/code/z_bgcheck.c. Function bodies unchanged, except that CollisionPoly_GetVertices names the vertex words by
 * index (include/z3Dbgcheck.h has no union). BgCheck_Vec3sToVec3f is static here: MM3D inlines it into
 * CollisionPoly_GetVertices and has no copy of its own. BgCheck_PosInStaticBoundingBox writes its minimum tests as
 * `bound > pos` (mm: `pos < bound`), the order MM3D compares them in. SurfaceType_IsIgnoredByProjectiles, FUN_002367bc
 * and SurfaceType_IsFloorConveyor return the flag test directly (FUN_002367bc is mm's SurfaceType_IsIgnoredByEntities;
 * the game has two copies of its code); mm keeps it in a u32 first, which compiles to ANDS.
 * FUN_001f54f0 (mm's SurfaceType_IsFloorDekuFlower) does the same with vtxData[1] bit 0x4000 (mm's flags_vIB).
 * The shape is shared, so the symbol is FUN_.
 * SurfaceType_GetData inlines BgCheck_GetCollisionHeader, as MM3D does; the surface-type getters that call it out of
 * line are in z_bgcheck_2.cpp.
 * BgActor_SetActor (static, inlined into DynaPoly_SetBgActor) copies the scale with Math_Vec3f_Copy, as MM3D calls
 * it there, where mm assigns it.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6).
 */
#include "global.h"

extern "C" {

static void BgCheck_Vec3sToVec3f(Vec3s* src, Vec3f* dest) {
    dest->x = src->x;
    dest->y = src->y;
    dest->z = src->z;
}

void FUN_00388814(Vec3s* dest, Vec3f* src) {
    dest->x = src->x;
    dest->y = src->y;
    dest->z = src->z;
}

s32 func_800BFDEC(CollisionPoly* polyA, CollisionPoly* polyB, u32* outVtxId0, u32* outVtxId1) {
    s32 vtxIdA[3];
    s32 vtxIdB[3];
    s32 i;
    s32 j;
    s32 count;

    *outVtxId0 = *outVtxId1 = 0;
    for (i = 0; i < ARRAY_COUNT(vtxIdA); i++) {
        vtxIdA[i] = COLPOLY_VTX_INDEX(polyA->vtxData[i]);
        vtxIdB[i] = COLPOLY_VTX_INDEX(polyB->vtxData[i]);
    }

    count = 0;
    for (i = 0; i < 2; i++) {
        for (j = i + 1; j < 3; j++) {
            if (vtxIdA[i] == vtxIdB[j]) {
                if (count == 0) {
                    *outVtxId0 = vtxIdA[i];
                } else if (count == 1) {
                    *outVtxId1 = vtxIdA[i];
                }
                count++;
            }
        }
    }
    return count;
}

void CollisionPoly_GetNormalF(CollisionPoly* poly, f32* nx, f32* ny, f32* nz) {
    *nx = COLPOLY_GET_NORMAL(poly->normal.x);
    *ny = COLPOLY_GET_NORMAL(poly->normal.y);
    *nz = COLPOLY_GET_NORMAL(poly->normal.z);
}

void CollisionPoly_GetVertices(CollisionPoly* poly, Vec3s* vtxList, Vec3f* dest) {
    BgCheck_Vec3sToVec3f(&vtxList[COLPOLY_VTX_INDEX(poly->vtxData[0])], &dest[0]);
    BgCheck_Vec3sToVec3f(&vtxList[COLPOLY_VTX_INDEX(poly->vtxData[1])], &dest[1]);
    BgCheck_Vec3sToVec3f(&vtxList[poly->vtxData[2]], &dest[2]);
}

s32 BgCheck_CheckLineInSubdivision(StaticLineTest* arg0) {
    s32 result = false;

    if ((arg0->bccFlags & BGCHECK_CHECK_FLOOR) && (arg0->lookup->floor.head != SS_NULL)) {
        arg0->ssList = &arg0->lookup->floor;
        if (BgCheck_CheckLineAgainstSSList(arg0)) {
            result = true;
        }
    }

    if ((arg0->bccFlags & BGCHECK_CHECK_WALL) && (arg0->lookup->wall.head != SS_NULL)) {
        arg0->ssList = &arg0->lookup->wall;
        if (BgCheck_CheckLineAgainstSSList(arg0)) {
            result = true;
        }
    }

    if ((arg0->bccFlags & BGCHECK_CHECK_CEILING) && (arg0->lookup->ceiling.head != SS_NULL)) {
        arg0->ssList = &arg0->lookup->ceiling;
        if (BgCheck_CheckLineAgainstSSList(arg0)) {
            result = true;
        }
    }
    return result;
}

void BgCheck_GetStaticLookupIndicesFromPos(CollisionContext* colCtx, Vec3f* pos, Vec3i* sector) {
    sector->x = (pos->x - colCtx->minBounds.x) * colCtx->subdivLengthInv.x;
    sector->y = (pos->y - colCtx->minBounds.y) * colCtx->subdivLengthInv.y;
    sector->z = (pos->z - colCtx->minBounds.z) * colCtx->subdivLengthInv.z;

    if (sector->x < 0) {
        sector->x = 0;
    } else if (sector->x >= colCtx->subdivAmount.x) {
        sector->x = colCtx->subdivAmount.x - 1;
    }

    if (sector->y < 0) {
        sector->y = 0;
    } else if (sector->y >= colCtx->subdivAmount.y) {
        sector->y = colCtx->subdivAmount.y - 1;
    }

    if (sector->z < 0) {
        sector->z = 0;
    } else if (sector->z >= colCtx->subdivAmount.z) {
        sector->z = colCtx->subdivAmount.z - 1;
    }
}

f32 FUN_004c0d6c(CollisionContext* colCtx, CollisionPoly** outPoly, Vec3f* pos) {
    s32 bgId;

    return BgCheck_RaycastFloorImpl(NULL, colCtx, COLPOLY_IGNORE_ENTITY, outPoly, &bgId, pos, NULL, 0x1C, 1.0f, 0);
}

f32 BgCheck_EntityRaycastFloor2(PlayState* play, CollisionContext* colCtx, CollisionPoly** outPoly, Vec3f* pos) {
    s32 bgId;

    return BgCheck_RaycastFloorImpl(play, colCtx, COLPOLY_IGNORE_ENTITY, outPoly, &bgId, pos, NULL, 0x1C, 1.0f, 0);
}

f32 BgCheck_EntityRaycastFloor2_1(PlayState* play, CollisionContext* colCtx, CollisionPoly** outPoly, Vec3f* pos) {
    s32 bgId;

    return BgCheck_RaycastFloorImpl(play, colCtx, COLPOLY_IGNORE_ENTITY, outPoly, &bgId, pos, NULL, 0x1C, 1.0f, 1);
}

f32 FUN_001e0f24(CollisionContext* colCtx, CollisionPoly** outPoly, s32* bgId, Vec3f* pos) {
    return BgCheck_RaycastFloorImpl(NULL, colCtx, COLPOLY_IGNORE_ENTITY, outPoly, bgId, pos, NULL, 0x1C, 1.0f, 0);
}

f32 BgCheck_EntityRaycastFloor5(CollisionContext* colCtx, CollisionPoly** outPoly, s32* outBgId, Actor* actor,
                                Vec3f* pos) {
    return BgCheck_RaycastFloorImpl(NULL, colCtx, COLPOLY_IGNORE_ENTITY, outPoly, outBgId, pos, actor, 0x1C, 1.0f, 0);
}

f32 BgCheck_EntityRaycastFloor6(CollisionContext* colCtx, CollisionPoly** outPoly, s32* bgId, Actor* actor, Vec3f* pos,
                                f32 checkDist) {
    return BgCheck_RaycastFloorImpl(NULL, colCtx, COLPOLY_IGNORE_ENTITY, outPoly, bgId, pos, actor, 0x1C, checkDist, 0);
}

f32 FUN_00222530(CollisionContext* colCtx, CollisionPoly** outPoly, s32* bgId, Actor* actor, Vec3f* pos) {
    return BgCheck_RaycastFloorImpl(NULL, colCtx, COLPOLY_IGNORE_ENTITY, outPoly, bgId, pos, actor, 0x06, 1.0f, 0);
}

f32 BgCheck_CameraRaycastFloor2(CollisionContext* colCtx, CollisionPoly** outPoly, s32* bgId, Vec3f* pos) {
    return BgCheck_RaycastFloorImpl(NULL, colCtx, COLPOLY_IGNORE_CAMERA, outPoly, bgId, pos, NULL, 0x06, 1.0f, 0);
}

s32 BgCheck_EntitySphVsWall1(CollisionContext* colCtx, Vec3f* posResult, Vec3f* posNext, Vec3f* posPrev, f32 radius,
                             CollisionPoly** outPoly, f32 checkHeight) {
    s32 bgId;

    return BgCheck_CheckWallImpl(colCtx, COLPOLY_IGNORE_ENTITY, posResult, posNext, posPrev, radius, outPoly, &bgId,
                                 NULL, checkHeight, 0);
}

s32 BgCheck_EntityCheckCeiling(CollisionContext* colCtx, f32* outY, Vec3f* pos, f32 checkHeight,
                               CollisionPoly** outPoly, s32* outBgId, Actor* actor) {
    return BgCheck_CheckCeilingImpl(colCtx, COLPOLY_IGNORE_ENTITY, outY, pos, checkHeight, outPoly, outBgId, actor);
}

s32 BgCheck_SphVsFirstPoly(CollisionContext* colCtx, Vec3f* center, f32 radius) {
    CollisionPoly* poly;
    s32 bgId;

    return BgCheck_SphVsFirstPolyImpl(colCtx, COLPOLY_IGNORE_NONE, &poly, &bgId, center, radius, NULL,
                                      BGCHECK_IGNORE_NONE);
}

s32 BgCheck_SphVsFirstWall(CollisionContext* colCtx, Vec3f* center, f32 radius) {
    CollisionPoly* poly;
    s32 bgId;

    return BgCheck_SphVsFirstPolyImpl(colCtx, COLPOLY_IGNORE_NONE, &poly, &bgId, center, radius, NULL,
                                      BGCHECK_IGNORE_FLOOR | BGCHECK_IGNORE_CEILING);
}

s32 BgCheck_PosInStaticBoundingBox(CollisionContext* colCtx, Vec3f* pos) {
    if (((colCtx->minBounds.x - BGCHECK_SUBDIV_OVERLAP) > pos->x) ||
        ((colCtx->maxBounds.x + BGCHECK_SUBDIV_OVERLAP) < pos->x) ||
        ((colCtx->minBounds.y - BGCHECK_SUBDIV_OVERLAP) > pos->y) ||
        ((colCtx->maxBounds.y + BGCHECK_SUBDIV_OVERLAP) < pos->y) ||
        ((colCtx->minBounds.z - BGCHECK_SUBDIV_OVERLAP) > pos->z) ||
        ((colCtx->maxBounds.z + BGCHECK_SUBDIV_OVERLAP) < pos->z)) {
        return false;
    }
    return true;
}

CollisionHeader* BgCheck_GetCollisionHeader(CollisionContext* colCtx, s32 bgId) {
    if (bgId == BGCHECK_SCENE) {
        return colCtx->colHeader;
    }
    if ((bgId < 0) || (bgId > BG_ACTOR_MAX)) {
        return NULL;
    }
    if (!(colCtx->dyna.bgActorFlags[bgId] & BGACTOR_IN_USE)) {
        return NULL;
    }
    return colCtx->dyna.bgActors[bgId].colHeader;
}

s32 FUN_002367bc(CollisionContext* colCtx, CollisionPoly* poly, s32 bgId) {
    if (BgCheck_GetCollisionHeader(colCtx, bgId) == NULL) {
        return true;
    }
    return !!(poly->vtxData[0] & 0x4000);
}

s32 FUN_001f54f0(CollisionContext* colCtx, CollisionPoly* poly, s32 bgId) {
    if (BgCheck_GetCollisionHeader(colCtx, bgId) == NULL) {
        return true;
    }
    return !!(poly->vtxData[1] & 0x4000);
}

s32 SurfaceType_IsIgnoredByProjectiles(CollisionContext* colCtx, CollisionPoly* poly, s32 bgId) {
    if (BgCheck_GetCollisionHeader(colCtx, bgId) == NULL) {
        return true;
    }
    return !!(poly->vtxData[0] & 0x8000);
}

s32 SurfaceType_IsFloorConveyor(CollisionContext* colCtx, CollisionPoly* poly, s32 bgId) {
    if (BgCheck_GetCollisionHeader(colCtx, bgId) == NULL) {
        return true;
    }
    if (poly == NULL) {
        return false;
    }
    return !!COLPOLY_VTX_CHECK_FLAGS_ANY(poly->vtxData[1], COLPOLY_IS_FLOOR_CONVEYOR);
}

s32 DynaPoly_IsBgIdBgActor(s32 bgId) {
    if ((bgId < 0) || (bgId >= BG_ACTOR_MAX)) {
        return false;
    }
    return true;
}

DynaPolyActor* DynaPoly_GetActor(CollisionContext* colCtx, s32 bgId) {
    if (!DynaPoly_IsBgIdBgActor(bgId) || !(colCtx->dyna.bgActorFlags[bgId] & BGACTOR_IN_USE) ||
        (colCtx->dyna.bgActorFlags[bgId] & BGACTOR_1)) {
        return NULL;
    }
    return (DynaPolyActor*)colCtx->dyna.bgActors[bgId].actor;
}

static void BgActor_SetActor(BgActor* bgActor, Actor* actor, CollisionHeader* colHeader) {
    bgActor->actor = actor;
    bgActor->colHeader = colHeader;
    Math_Vec3f_Copy(&bgActor->prevTransform.scale, &actor->scale);
    bgActor->prevTransform.rot = actor->shape.rot;
    bgActor->prevTransform.rot.x--;
    CopyF32(&bgActor->prevTransform.pos.x, &actor->world.pos.x);
    CopyF32(&bgActor->prevTransform.pos.y, &actor->world.pos.y);
    CopyF32(&bgActor->prevTransform.pos.z, &actor->world.pos.z);
    Math_Vec3f_Copy(&bgActor->curTransform.scale, &actor->scale);
    bgActor->curTransform.rot = actor->shape.rot;
    CopyF32(&bgActor->curTransform.pos.x, &actor->world.pos.x);
    CopyF32(&bgActor->curTransform.pos.y, &actor->world.pos.y);
    CopyF32(&bgActor->curTransform.pos.z, &actor->world.pos.z);
}

s32 DynaPoly_SetBgActor(PlayState* play, DynaCollisionContext* dyna, Actor* actor, CollisionHeader* colHeader) {
    s32 bgId;
    s32 foundSlot = false;

    for (bgId = 0; bgId < BG_ACTOR_MAX; bgId++) {
        if (!(dyna->bgActorFlags[bgId] & BGACTOR_IN_USE)) {
            dyna->bgActorFlags[bgId] |= BGACTOR_IN_USE;
            foundSlot = true;
            break;
        }
    }

    if (foundSlot == false) {
        return BG_ACTOR_MAX;
    }

    BgActor_SetActor(&dyna->bgActors[bgId], actor, colHeader);
    dyna->bitFlag |= DYNAPOLY_INVALIDATE_LOOKUP;

    dyna->bgActorFlags[bgId] &= ~BGACTOR_1;
    return bgId;
}

void DynaPoly_DeleteBgActor(PlayState* play, DynaCollisionContext* dyna, s32 bgId) {
    DynaPolyActor* actor;

    if (!DynaPoly_IsBgIdBgActor(bgId)) {
        return;
    }
    actor = DynaPoly_GetActor(&play->colCtx, bgId);
    if (actor != NULL) {
        actor->bgId = BGACTOR_NEG_ONE;
        dyna->bgActors[bgId].actor = NULL;
        dyna->bgActorFlags[bgId] |= BGACTOR_1;
    }
}

void DynaPoly_UnsetAllInteractFlags(PlayState* play, DynaCollisionContext* dyna, Actor* actor) {
    DynaPolyActor* dynaActor;
    s32 i;

    for (i = 0; i < BG_ACTOR_MAX; i++) {
        if ((dyna->bgActorFlags[i] & BGACTOR_IN_USE)) {
            dynaActor = DynaPoly_GetActor(&play->colCtx, i);
            if ((dynaActor != NULL) && (&dynaActor->actor == actor)) {
                FUN_001afc80((DynaPolyActor*)actor);
                break;
            }
        }
    }
}

void FUN_004d66a0(PlayState* play, DynaCollisionContext* dyna, s32 bgId) {
    if (DynaPoly_IsBgIdBgActor(bgId)) {
        dyna->bgActorFlags[bgId] |= BGACTOR_COLLISION_DISABLED;
        dyna->bitFlag |= DYNAPOLY_INVALIDATE_LOOKUP;
    }
}

void FUN_004e9810(PlayState* play, DynaCollisionContext* dyna, s32 bgId) {
    if (DynaPoly_IsBgIdBgActor(bgId)) {
        dyna->bgActorFlags[bgId] &= ~BGACTOR_COLLISION_DISABLED;
        dyna->bitFlag |= DYNAPOLY_INVALIDATE_LOOKUP;
    }
}

void FUN_004d6674(PlayState* play, DynaCollisionContext* dyna, s32 bgId) {
    if (DynaPoly_IsBgIdBgActor(bgId)) {
        dyna->bgActorFlags[bgId] |= BGACTOR_CEILING_COLLISION_DISABLED;
        dyna->bitFlag |= DYNAPOLY_INVALIDATE_LOOKUP;
    }
}

void DynaPoly_EnableCeilingCollision(PlayState* play, DynaCollisionContext* dyna, s32 bgId) {
    if (DynaPoly_IsBgIdBgActor(bgId)) {
        dyna->bgActorFlags[bgId] &= ~BGACTOR_CEILING_COLLISION_DISABLED;
        dyna->bitFlag |= DYNAPOLY_INVALIDATE_LOOKUP;
    }
}

void FUN_004e983c(PlayState* play, DynaCollisionContext* dyna, s32 bgId) {
    if (DynaPoly_IsBgIdBgActor(bgId)) {
        dyna->bgActorFlags[bgId] |= BGACTOR_FLOOR_COLLISION_DISABLED;
        dyna->bitFlag |= DYNAPOLY_INVALIDATE_LOOKUP;
    }
}

void DynaPoly_EnableFloorCollision(PlayState* play, DynaCollisionContext* dyna, s32 bgId) {
    if (DynaPoly_IsBgIdBgActor(bgId)) {
        dyna->bgActorFlags[bgId] &= ~BGACTOR_FLOOR_COLLISION_DISABLED;
        dyna->bitFlag |= DYNAPOLY_INVALIDATE_LOOKUP;
    }
}

u32 SurfaceType_GetData(CollisionContext* colCtx, CollisionPoly* poly, s32 bgId, s32 dataIdx) {
    CollisionHeader* colHeader;
    SurfaceType* surfaceTypes;

    colHeader = BgCheck_GetCollisionHeader(colCtx, bgId);
    if ((colHeader == NULL) || (poly == NULL)) {
        return 0;
    }
    surfaceTypes = colHeader->surfaceTypeList;
    if (surfaceTypes == NULL) {
        return 0;
    }
    return surfaceTypes[poly->type].data[dataIdx];
}
}
