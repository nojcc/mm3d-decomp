/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/code/z_bgcheck.c: BgCheck_SphVsFirstDynaPolyList. CollisionPoly_SphVsPoly, CollisionPoly_GetVertices and
 * CollisionPoly_GetNormalF are static and inlined, over the dynamic collision's polygon. MM3D's:
 * - a dynamic polygon is 0x20 bytes (0x237334), and its vertices are floats (0x23739C to 0x2373F8);
 * - its normal is three floats at 0x14, where mm converts the polygon's s16 one (0x2373FC to 0x237410);
 * - the plane distance is a float, mm's an s16 (0x237414);
 * - the sphere and the triangle are on the stack, mm's are static (0x237424 to 0x237434);
 * - the sphere's centre is copied whole, where mm converts each part to an s16 (0x23741C, 0x237420);
 * - its radius is a float, mm's an s16 (0x237428), and FUN_0023c818 is where mm calls Math3D_TriVsSphIntersect.
 * CopyF32 and CopyVec3f copy floats where the game's bytes copy them through a core register (CONTRIBUTING section 6);
 * three CopyF32 for each vertex do not match. */
#include "copy_vec3f.h"
#include "global.h"

static void CollisionPoly_GetNormalF(Unk2372E8Poly* poly, f32* nx, f32* ny, f32* nz) {
    CopyF32(nx, &poly->unk_14.x);
    CopyF32(ny, &poly->unk_14.y);
    CopyF32(nz, &poly->unk_14.z);
}

static void CollisionPoly_GetVertices(Unk2372E8Poly* poly, Vec3f* vtxList, Vec3f* dest) {
    CopyVec3f(&dest[0], &vtxList[COLPOLY_VTX_INDEX(poly->poly.vtxData[0])]);
    CopyVec3f(&dest[1], &vtxList[COLPOLY_VTX_INDEX(poly->poly.vtxData[1])]);
    CopyVec3f(&dest[2], &vtxList[poly->poly.vtxData[2]]);
}

static s32 CollisionPoly_SphVsPoly(Unk2372E8Poly* poly, Vec3f* vtxList, Vec3f* center, f32 radius) {
    Spheref sphere;
    TriNorm tri;
    Vec3f intersect;

    CollisionPoly_GetVertices(poly, vtxList, tri.vtx);
    CollisionPoly_GetNormalF(poly, &tri.plane.normal.x, &tri.plane.normal.y, &tri.plane.normal.z);
    CopyF32(&tri.plane.originDist, &poly->poly.dist);
    sphere.center = *center;
    sphere.radius = radius;
    return FUN_0023c818(&sphere, &tri, &intersect);
}

extern "C" {

s32 BgCheck_SphVsFirstDynaPolyList(CollisionContext* colCtx, u16 xpFlags, CollisionPoly** outPoly, Vec3f* center,
                                   f32 radius, SSList* ssList, Actor* actor, s32 bgId) {
    Unk2372E8Poly* curPoly;
    DynaCollisionContext* dyna;
    SSNode* curNode;
    s32 curPolyId;

    if (ssList->head == SS_NULL) {
        return false;
    }
    dyna = &colCtx->dyna;
    curNode = &dyna->polyNodes.tbl[ssList->head];
    while (true) {
        curPolyId = curNode->polyId;
        curPoly = &dyna->polyList[curPolyId];
        if (COLPOLY_VTX_CHECK_FLAGS_ANY(curPoly->poly.vtxData[0], xpFlags) ||
            (COLPOLY_VTX_CHECK_FLAGS_ANY(curPoly->poly.vtxData[1], COLPOLY_VIB_FLAG_4) &&
             (((actor != NULL) && (actor->category != ACTORCAT_PLAYER)) ||
              ((actor == NULL) && (xpFlags != COLPOLY_IGNORE_CAMERA))))) {
            if (curNode->next == SS_NULL) {
                break;
            } else {
                curNode = &dyna->polyNodes.tbl[curNode->next];
                continue;
            }
        }
        if (CollisionPoly_SphVsPoly(curPoly, dyna->vtxList, center, radius)) {
            *outPoly = &curPoly->poly;
            return true;
        }
        if (curNode->next == SS_NULL) {
            break;
        } else {
            curNode = &dyna->polyNodes.tbl[curNode->next];
            continue;
        }
    }
    return false;
}
}
