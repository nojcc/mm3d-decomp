/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/sys_math3d.c.
 * Function bodies unchanged; IS_ZERO's threshold is MM3D's (include/macros.h). Math3D_PointOnDirectedLine
 * and Math3D_Plane are static here: MM3D inlines them into their callers and has no copy of its own.
 * Math3D_TriChkPointParaXIntersect, Math3D_TriChkPointParaYIntersectDist, Math3D_TriChkPointParaZIntersect and
 * the three Math3D_TriChkLineSegPara*Intersect: mm passes detMax 300.0f to the Para*Impl check; MM3D passes 10.0f.
 * Math3D_TriChkLineSegParaXIntersect and Math3D_TriChkLineSegParaZIntersect keep their plane position on the stack,
 * not in mm's function static. Math3D_SurfaceNorm keeps its two differences on the stack too (mm: function statics),
 * with Math3D_Vec3f_Cross inlined. Math3D_UDistPlaneToPos is NON_MATCHING.
 * Math3D_TriChkPointParaX, Math3D_TriChkPointParaY and Math3D_TriChkPointParaZ are static here: MM3D inlines them
 * into Math3D_TriLineIntersect; they pass detMax 10.0f to the Para*Impl check where mm passes 300.0f.
 * Math3D_TriLineIntersect copies linePointB to intersect one float at a time through core registers (mm: a struct
 * copy). Math3D_LineSegVsPlane copies its points one float at a time too (mm: struct copies), the y and z through core
 * registers; the x is already in a float register. Math3D_LineSegFindPlaneIntersect is static (MM3D inlines it).
 * Math3D_GetSphVsTriIntersectPoint: the sphere is MM3D's Spheref (mm: Sphere16); mm's two function statics are
 * locals; it calls Math_Vec3f_DistXYZ where mm calls Math3D_Vec3f_DistXYZ, and copies the sphere's center and the
 * result one float at a time through core registers.
 * Math3D_Vec3f_DistXYZ only calls Math_Vec3f_DistXYZ (z_lib.cpp), the function after it; armlink's --branchnop made
 * that tail call a NOP.
 * Math3D_PointRelativeToCubeVertices writes each test the other way round (`point > max`; MM3D's).
 * Math3D_PointRelativeToCubeEdges writes its six upper-bound tests the other way round too (from 0x1D40EC).
 * Math3D_PointInSquare2D writes its two lower-bound tests the other way round (`upperLeftX <= x`; MM3D's).
 * Math3D_SphVsSphOverlapCenterDist is static (MM3D inlines it into Math3D_SphVsSphOverlap); its overlap threshold is
 * 0.0001f (mm's 0.008f).
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6).
 * Math3D_DefPlane is NON_MATCHING: its normal is a local, as the game stores none (mm's is a function static).
 * Math3D_LineVsSph is NON_MATCHING: MM3D's sphere is made of floats, and the point nearest its centre is a local. */
#include "global.h"

extern "C" {

static void Math3D_PointOnDirectedLine(Vec3f* v0, Vec3f* dir, f32 scale, Vec3f* ret) {
    ret->x = (dir->x * scale) + v0->x;
    ret->y = (dir->y * scale) + v0->y;
    ret->z = (dir->z * scale) + v0->z;
}

static f32 Math3D_Plane(Plane* plane, Vec3f* pointOnPlane) {
    return (plane->normal.x * pointOnPlane->x) + (plane->normal.y * pointOnPlane->y) +
           (plane->normal.z * pointOnPlane->z) + plane->originDist;
}

void Math3D_LineSplitRatio(Vec3f* v0, Vec3f* v1, f32 ratio, Vec3f* ret) {
    Vec3f diff;

    Math_Vec3f_Diff(v1, v0, &diff);
    Math3D_PointOnDirectedLine(v0, &diff, ratio, ret);
}

f32 Math3D_Cos(Vec3f* a, Vec3f* b) {
    f32 ret;

    Math3D_CosOut(a, b, &ret);
    return ret;
}

s32 Math3D_CosOut(Vec3f* a, Vec3f* b, f32* dst) {
    f32 magProduct = Math3D_Vec3fMagnitude(a) * Math3D_Vec3fMagnitude(b);

    if (IS_ZERO(magProduct)) {
        *dst = 0.0f;
        return true;
    }
    *dst = ((a->x * b->x) + (a->y * b->y) + (a->z * b->z)) / magProduct;
    return false;
}

s32 FUN_001b2d90(Vec3f* v0, Vec3f* v1, Vec3f* v2, f32 centerZ, f32 centerX, f32 radius) {
    f32 min;
    f32 max;

    if (v0->x < v1->x) {
        min = v0->x;
        max = v1->x;
    } else {
        min = v1->x;
        max = v0->x;
    }

    if (min > v2->x) {
        min = v2->x;
    } else if (max < v2->x) {
        max = v2->x;
    }

    if ((centerX < (min - radius)) || ((max + radius) < centerX)) {
        return false;
    }

    if (v0->z < v1->z) {
        min = v0->z;
        max = v1->z;
    } else {
        min = v1->z;
        max = v0->z;
    }

    if (min > v2->z) {
        min = v2->z;
    } else if (max < v2->z) {
        max = v2->z;
    }

    if ((centerZ < (min - radius)) || ((max + radius) < centerZ)) {
        return false;
    }
    return true;
}

f32 Math3D_Dist1DSq(f32 a, f32 b) {
    return SQ(a) + SQ(b);
}

f32 Math3D_Dist1D(f32 a, f32 b) {
    return sqrtf(Math3D_Dist1DSq(a, b));
}

f32 Math3D_Dist2DSq(f32 x0, f32 y0, f32 x1, f32 y1) {
    return Math3D_Dist1DSq(x0 - x1, y0 - y1);
}

f32 Math3D_Dist2D(f32 x0, f32 y0, f32 x1, f32 y1) {
    return sqrtf(Math3D_Dist2DSq(x0, y0, x1, y1));
}

f32 Math3D_Vec3fMagnitudeSq(Vec3f* vec) {
    return SQ(vec->x) + SQ(vec->y) + SQ(vec->z);
}

f32 Math3D_Vec3fMagnitude(Vec3f* vec) {
    return sqrtf(Math3D_Vec3fMagnitudeSq(vec));
}

f32 Math3D_Vec3fDistSq(Vec3f* a, Vec3f* b) {
    Vec3f diff;

    Math_Vec3f_Diff(a, b, &diff);

    return Math3D_Vec3fMagnitudeSq(&diff);
}

f32 Math3D_Vec3f_DistXYZ(Vec3f* a, Vec3f* b) {
    return Math_Vec3f_DistXYZ(a, b);
}

void Math3D_Vec3f_Cross(Vec3f* a, Vec3f* b, Vec3f* ret) {
    ret->x = (a->y * b->z) - (a->z * b->y);
    ret->y = (a->z * b->x) - (a->x * b->z);
    ret->z = (a->x * b->y) - (a->y * b->x);
}

void Math3D_SurfaceNorm(Vec3f* va, Vec3f* vb, Vec3f* vc, Vec3f* normal) {
    Vec3f abDiff;
    Vec3f acDiff;

    Math_Vec3f_Diff(vb, va, &abDiff);
    Math_Vec3f_Diff(vc, va, &acDiff);
    Math3D_Vec3f_Cross(&abDiff, &acDiff, normal);
}

s32 Math3D_LineSegMakePerpLineSeg(Vec3f* lineAPointA, Vec3f* lineAPointB, Vec3f* lineBPointA, Vec3f* lineBPointB,
                                  Vec3f* lineAClosestToB, Vec3f* lineBClosestToA) {
    f32 magSq;
    f32 scaleB;
    f32 lineAx = lineAPointB->x - lineAPointA->x;
    f32 lineAy = lineAPointB->y - lineAPointA->y;
    f32 lineAz = lineAPointB->z - lineAPointA->z;
    f32 lineBx = lineBPointB->x - lineBPointA->x;
    f32 lineBy = lineBPointB->y - lineBPointA->y;
    f32 lineBz = lineBPointB->z - lineBPointA->z;
    f32 compAAlongB;
    f32 compBAAlongB;
    Vec3f lineAPerpB;
    Vec3f lineBAPerpB;
    f32 tA;
    f32 tB;

    magSq = SQ(lineBx) + SQ(lineBy) + SQ(lineBz);
    if (IS_ZERO(magSq)) {
        return false;
    }

    scaleB = 1.0f / magSq;

    compAAlongB = ((lineAx * lineBx) + (lineAy * lineBy) + (lineAz * lineBz)) * scaleB;

    compBAAlongB = ((lineBx * (lineAPointA->x - lineBPointA->x)) + (lineBy * (lineAPointA->y - lineBPointA->y)) +
                    (lineBz * (lineAPointA->z - lineBPointA->z))) *
                   scaleB;

    lineAPerpB.x = lineAx - (lineBx * compAAlongB);
    lineAPerpB.y = lineAy - (lineBy * compAAlongB);
    lineAPerpB.z = lineAz - (lineBz * compAAlongB);

    magSq = SQXYZ(lineAPerpB);
    if (IS_ZERO(magSq)) {
        return false;
    }

    lineBAPerpB.x = (lineAPointA->x - lineBPointA->x) - (lineBx * compBAAlongB);
    lineBAPerpB.y = (lineAPointA->y - lineBPointA->y) - (lineBy * compBAAlongB);
    lineBAPerpB.z = (lineAPointA->z - lineBPointA->z) - (lineBz * compBAAlongB);

    tA = -DOTXYZ(lineAPerpB, lineBAPerpB) / magSq;
    lineAClosestToB->x = (lineAx * tA) + lineAPointA->x;
    lineAClosestToB->y = (lineAy * tA) + lineAPointA->y;
    lineAClosestToB->z = (lineAz * tA) + lineAPointA->z;

    tB = (compAAlongB * tA) + compBAAlongB;
    lineBClosestToA->x = (lineBx * tB) + lineBPointA->x;
    lineBClosestToA->y = (lineBy * tB) + lineBPointA->y;
    lineBClosestToA->z = (lineBz * tB) + lineBPointA->z;

    return true;
}

f32 Math3D_LineClosestToPoint(InfiniteLine* line, Vec3f* pos, Vec3f* closestPoint) {
    f32 dirMagnitudeSq = Math3D_Vec3fMagnitudeSq(&line->dir);
    f32 t;

    if (IS_ZERO(dirMagnitudeSq)) {
        Math_Vec3f_Copy(closestPoint, pos);
        //! @bug Missing early return
    }

    t = (((pos->x - line->point.x) * line->dir.x) + ((pos->y - line->point.y) * line->dir.y) +
         ((pos->z - line->point.z) * line->dir.z)) /
        dirMagnitudeSq;
    closestPoint->x = (line->dir.x * t) + line->point.x;
    closestPoint->y = (line->dir.y * t) + line->point.y;
    closestPoint->z = (line->dir.z * t) + line->point.z;

    return t;
}

s32 Math3D_PointRelativeToCubeFaces(Vec3f* point, Vec3f* min, Vec3f* max) {
    s32 ret = 0;

    if (point->x > max->x) {
        ret = 1;
    } else if (point->x < min->x) {
        ret |= 2;
    }

    if (point->y > max->y) {
        ret |= 4;
    } else if (point->y < min->y) {
        ret |= 8;
    }

    if (point->z > max->z) {
        ret |= 0x10;
    } else if (point->z < min->z) {
        ret |= 0x20;
    }

    return ret;
}

s32 Math3D_PointRelativeToCubeVertices(Vec3f* point, Vec3f* min, Vec3f* max) {
    s32 ret = 0;

    if ((point->x + point->y + point->z) > (max->x + max->y + max->z)) {
        ret = 1;
    }

    if ((-point->x + point->y + point->z) > (-min->x + max->y + max->z)) {
        ret |= 2;
    }

    if ((-point->x + point->y - point->z) > (-min->x + max->y - min->z)) {
        ret |= 4;
    }

    if ((point->x + point->y - point->z) > (max->x + max->y - min->z)) {
        ret |= 8;
    }

    if ((point->x - point->y + point->z) > (max->x - min->y + max->z)) {
        ret |= 0x10;
    }

    //! @bug: The next 2 conditions are the same check.
    if ((-point->x - point->y + point->z) > (-min->x - min->y + max->z)) {
        ret |= 0x20;
    }

    if ((-point->x - point->y + point->z) > (-min->x - min->y + max->z)) {
        ret |= 0x40;
    }

    if ((-point->x - point->y - point->z) > (-min->x - min->y - min->z)) {
        ret |= 0x80;
    }
    return ret;
}

f32 Math3D_PlaneF(f32 nx, f32 ny, f32 nz, f32 originDist, Vec3f* pointOnPlane) {
    return (nx * pointOnPlane->x) + (ny * pointOnPlane->y) + (nz * pointOnPlane->z) + originDist;
}

#ifdef NON_MATCHING
// 16 words off: the game keeps the copy after each of the first two tests apart, where armcc merges them.
static s32 Math3D_LineSegFindPlaneIntersect(f32 pointADist, f32 pointBDist, Vec3f* pointA, Vec3f* pointB,
                                            Vec3f* intersect) {
    f32 distDiff = pointADist - pointBDist;

    if (IS_ZERO(distDiff)) {
        // both points lie on the plane.
        intersect->x = pointB->x;
        CopyF32(&intersect->y, &pointB->y);
        CopyF32(&intersect->z, &pointB->z);
        return false;
    }

    if (pointADist == 0.0f) {
        // pointA is on the plane
        intersect->x = pointA->x;
        CopyF32(&intersect->y, &pointA->y);
        CopyF32(&intersect->z, &pointA->z);
    } else if (pointBDist == 0.0f) {
        // pointB is on the plane
        intersect->x = pointB->x;
        CopyF32(&intersect->y, &pointB->y);
        CopyF32(&intersect->z, &pointB->z);
    } else {
        // place the point at the intersection point.
        Math3D_LineSplitRatio(pointA, pointB, pointADist / distDiff, intersect);
    }
    return true;
}

s32 Math3D_LineSegVsPlane(f32 nx, f32 ny, f32 nz, f32 originDist, Vec3f* linePointA, Vec3f* linePointB,
                          Vec3f* intersect, s32 fromFront) {
    f32 pointADist = Math3D_PlaneF(nx, ny, nz, originDist, linePointA);
    f32 pointBDist = Math3D_PlaneF(nx, ny, nz, originDist, linePointB);

    if ((pointADist * pointBDist) > 0.0f) {
        intersect->x = linePointB->x;
        CopyF32(&intersect->y, &linePointB->y);
        CopyF32(&intersect->z, &linePointB->z);
        return false;
    }

    if (fromFront && (pointADist < 0.0f) && (pointBDist > 0.0f)) {
        intersect->x = linePointB->x;
        CopyF32(&intersect->y, &linePointB->y);
        CopyF32(&intersect->z, &linePointB->z);
        return false;
    }

    return Math3D_LineSegFindPlaneIntersect(pointADist, pointBDist, linePointA, linePointB, intersect);
}
#endif

f32 Math3D_DistPlaneToPos(f32 nx, f32 ny, f32 nz, f32 originDist, Vec3f* p) {
    f32 normMagnitude = sqrtf(SQ(nx) + SQ(ny) + SQ(nz));

    if (IS_ZERO(normMagnitude)) {
        return 0.0f;
    }
    return Math3D_PlaneF(nx, ny, nz, originDist, p) / normMagnitude;
}

#ifdef NON_MATCHING
// 4 words off. It matches with the distance held in a local that mm does not have, which is steering (CONTRIBUTING
// section 6).
f32 Math3D_UDistPlaneToPos(f32 nx, f32 ny, f32 nz, f32 originDist, Vec3f* p) {
    return fabsf(Math3D_DistPlaneToPos(nx, ny, nz, originDist, p));
}
#endif

s32 Math3D_TriChkPointParaXIntersect(Vec3f* v0, Vec3f* v1, Vec3f* v2, f32 nx, f32 ny, f32 nz, f32 originDist, f32 y,
                                     f32 z, f32* xIntersect) {
    if (IS_ZERO(nx)) {
        return false;
    }

    if (Math3D_TriChkPointParaXImpl(v0, v1, v2, y, z, 10.0f, 1.0f, nx)) {
        *xIntersect = (((-ny * y) - (nz * z)) - originDist) / nx;
        return true;
    }

    return false;
}

s32 Math3D_TriChkLineSegParaYIntersect(Vec3f* v0, Vec3f* v1, Vec3f* v2, f32 nx, f32 ny, f32 nz, f32 originDist, f32 z,
                                       f32 x, f32* yIntersect, f32 y0, f32 y1) {
    f32 pointADist;
    f32 pointBDist;
    Vec3f planePos;

    if (IS_ZERO(ny)) {
        return false;
    }

    planePos.x = x;
    planePos.y = y0;
    planePos.z = z;

    pointADist = Math3D_PlaneF(nx, ny, nz, originDist, &planePos);
    planePos.y = y1;
    pointBDist = Math3D_PlaneF(nx, ny, nz, originDist, &planePos);

    if (((pointADist > 0.0f) && (pointBDist > 0.0f)) || ((pointADist < 0.0f) && (pointBDist < 0.0f))) {
        return false;
    }

    if (Math3D_TriChkPointParaYImpl(v0, v1, v2, z, x, 10.0f, 1.0f, ny)) {
        *yIntersect = (((-nx * x) - (nz * z)) - originDist) / ny;
        return true;
    }

    return false;
}

s32 Math3D_TriChkLineSegParaXIntersect(Vec3f* v0, Vec3f* v1, Vec3f* v2, f32 nx, f32 ny, f32 nz, f32 originDist, f32 y,
                                       f32 z, f32* xIntersect, f32 x0, f32 x1) {
    Vec3f planePos;
    f32 pointADist;
    f32 pointBDist;

    if (IS_ZERO(nx)) {
        return false;
    }

    planePos.x = x0;
    planePos.y = y;
    planePos.z = z;
    pointADist = Math3D_PlaneF(nx, ny, nz, originDist, &planePos);

    planePos.x = x1;
    pointBDist = Math3D_PlaneF(nx, ny, nz, originDist, &planePos);

    if (((pointADist > 0.0f) && (pointBDist > 0.0f)) || ((pointADist < 0.0f) && (pointBDist < 0.0f))) {
        return false;
    }

    if (Math3D_TriChkPointParaXImpl(v0, v1, v2, y, z, 10.0f, 1.0f, nx)) {
        *xIntersect = (((-ny * y) - (nz * z)) - originDist) / nx;
        return true;
    }
    return false;
}

s32 Math3D_TriChkPointParaYIntersectDist(Vec3f* v0, Vec3f* v1, Vec3f* v2, f32 nx, f32 ny, f32 nz, f32 originDist, f32 z,
                                         f32 x, f32* yIntersect, f32 chkDist) {
    if (IS_ZERO(ny)) {
        return false;
    }

    if (Math3D_TriChkPointParaYImpl(v0, v1, v2, z, x, 10.0f, chkDist, ny)) {
        *yIntersect = (((-nx * x) - (nz * z)) - originDist) / ny;
        return true;
    }

    return false;
}

s32 Math3D_TriChkPointParaYIntersectInsideTri(Vec3f* v0, Vec3f* v1, Vec3f* v2, f32 nx, f32 ny, f32 nz, f32 originDist,
                                              f32 z, f32 x, f32* yIntersect, f32 chkDist) {
    if (IS_ZERO(ny)) {
        return false;
    }

    if (Math3D_TriChkPointParaYImpl(v0, v1, v2, z, x, 0.0f, chkDist, ny)) {
        *yIntersect = (((-nx * x) - (nz * z)) - originDist) / ny;
        return true;
    }

    return false;
}

s32 Math3D_TriChkPointParaZIntersect(Vec3f* v0, Vec3f* v1, Vec3f* v2, f32 nx, f32 ny, f32 nz, f32 originDist, f32 x,
                                     f32 y, f32* zIntersect) {
    if (IS_ZERO(nz)) {
        return false;
    }

    if (Math3D_TriChkPointParaZImpl(v0, v1, v2, x, y, 10.0f, 1.0f, nz)) {
        *zIntersect = (((-nx * x) - (ny * y)) - originDist) / nz;
        return true;
    }

    return false;
}

s32 Math3D_TriChkLineSegParaZIntersect(Vec3f* v0, Vec3f* v1, Vec3f* v2, f32 nx, f32 ny, f32 nz, f32 originDist, f32 x,
                                       f32 y, f32* zIntersect, f32 z0, f32 z1) {
    Vec3f planePos;
    f32 pointADist;
    f32 pointBDist;

    if (IS_ZERO(nz)) {
        return false;
    }

    planePos.x = x;
    planePos.y = y;
    planePos.z = z0;
    pointADist = Math3D_PlaneF(nx, ny, nz, originDist, &planePos);

    planePos.z = z1;
    pointBDist = Math3D_PlaneF(nx, ny, nz, originDist, &planePos);

    if (((pointADist > 0.0f) && (pointBDist > 0.0f)) || ((pointADist < 0.0f) && (pointBDist < 0.0f))) {
        // points on the line segment are on the same side of the plane
        return false;
    }

    if (Math3D_TriChkPointParaZImpl(v0, v1, v2, x, y, 10.0f, 1.0f, nz)) {
        *zIntersect = (((-nx * x) - (ny * y)) - originDist) / nz;
        return true;
    }
    return false;
}

s32 Math3D_PointDistSqToLine2DImpl(f32 x0, f32 y0, f32 x1, f32 y1, f32 x2, f32 y2, f32* perpXOut, f32* perpYOut,
                                   f32* lineLenSq) {
    f32 perpendicularRatio;
    f32 xDiff = x2 - x1;
    f32 yDiff = y2 - y1;
    f32 distSq = SQ(xDiff) + SQ(yDiff);
    s32 ret = false;

    if (IS_ZERO(distSq)) {
        *lineLenSq = 0.0f;
        return false;
    }

    perpendicularRatio = ((x0 - x1) * xDiff + (y0 - y1) * yDiff) / distSq;
    if ((perpendicularRatio >= 0.0f) && (perpendicularRatio <= 1.0f)) {
        ret = true;
    }

    *perpXOut = (xDiff * perpendicularRatio) + x1;
    *perpYOut = (yDiff * perpendicularRatio) + y1;

    *lineLenSq = SQ(*perpXOut - x0) + SQ(*perpYOut - y0);
    return ret;
}

s32 Math3D_PointDistSqToLine2D(f32 x0, f32 y0, f32 x1, f32 y1, f32 x2, f32 y2, f32* lineLenSq) {
    f32 perpX;
    f32 perpY;

    return Math3D_PointDistSqToLine2DImpl(x0, y0, x1, y1, x2, y2, &perpX, &perpY, lineLenSq);
}

s32 FUN_001d9028(f32 x0, f32 y0, Vec3f* p1, Vec3f* p2, f32* lineLenSq) {
    f32 perpendicularRatio;
    f32 xDiff = p2->x - p1->x;
    f32 yDiff = p2->y - p1->y;
    f32 distSq = SQ(xDiff) + SQ(yDiff);
    f32 perpX;
    f32 perpY;
    s32 ret = false;

    if (IS_ZERO(distSq)) {
        *lineLenSq = 0.0f;
        return false;
    }

    perpendicularRatio = ((x0 - p1->x) * xDiff + (y0 - p1->y) * yDiff) / distSq;
    if ((perpendicularRatio >= 0.0f) && (perpendicularRatio <= 1.0f)) {
        ret = true;
    }
    perpX = (xDiff * perpendicularRatio) + p1->x;
    perpY = (yDiff * perpendicularRatio) + p1->y;
    *lineLenSq = SQ(perpX - x0) + SQ(perpY - y0);

    return ret;
}

s32 FUN_001d90bc(f32 y0, f32 z0, Vec3f* p1, Vec3f* p2, f32* lineLenSq) {
    f32 perpendicularRatio;
    f32 yDiff = p2->y - p1->y;
    f32 zDiff = p2->z - p1->z;
    f32 distSq = SQ(yDiff) + SQ(zDiff);
    f32 perpY;
    f32 perpZ;
    s32 ret = false;

    if (IS_ZERO(distSq)) {
        *lineLenSq = 0.0f;
        return false;
    }

    perpendicularRatio = ((y0 - p1->y) * yDiff + (z0 - p1->z) * zDiff) / distSq;
    if ((perpendicularRatio >= 0.0f) && (perpendicularRatio <= 1.0f)) {
        ret = true;
    }
    perpY = (yDiff * perpendicularRatio) + p1->y;
    perpZ = (zDiff * perpendicularRatio) + p1->z;
    *lineLenSq = SQ(perpY - y0) + SQ(perpZ - z0);

    return ret;
}

s32 FUN_001c00c0(f32 z0, f32 x0, Vec3f* p1, Vec3f* p2, f32* lineLenSq) {
    f32 perpendicularRatio;
    f32 zDiff = p2->z - p1->z;
    f32 xDiff = p2->x - p1->x;
    f32 distSq = SQ(zDiff) + SQ(xDiff);
    f32 perpZ;
    f32 perpX;
    s32 ret = false;

    if (IS_ZERO(distSq)) {
        *lineLenSq = 0.0f;
        return false;
    }

    perpendicularRatio = ((z0 - p1->z) * zDiff + (x0 - p1->x) * xDiff) / distSq;
    if ((perpendicularRatio >= 0.0f) && (perpendicularRatio <= 1.0f)) {
        ret = true;
    }
    perpZ = (zDiff * perpendicularRatio) + p1->z;
    perpX = (xDiff * perpendicularRatio) + p1->x;
    *lineLenSq = SQ(perpZ - z0) + SQ(perpX - x0);

    return ret;
}

s32 Math3D_TriVsTriIntersect(TriNorm* ta, TriNorm* tb, Vec3f* intersect) {
    f32 dist0 = Math3D_Plane(&ta->plane, &tb->vtx[0]);
    f32 dist1 = Math3D_Plane(&ta->plane, &tb->vtx[1]);
    f32 dist2 = Math3D_Plane(&ta->plane, &tb->vtx[2]);

    if (((dist0 > 0.0f) && (dist1 > 0.0f) && (dist2 > 0.0f)) ||
        (((dist0 < 0.0f) && (dist1 < 0.0f)) && (dist2 < 0.0f))) {
        return false;
    }

    dist0 = Math3D_Plane(&tb->plane, &ta->vtx[0]);
    dist1 = Math3D_Plane(&tb->plane, &ta->vtx[1]);
    dist2 = Math3D_Plane(&tb->plane, &ta->vtx[2]);

    if ((((dist0 > 0.0f) && (dist1 > 0.0f)) && (dist2 > 0.0f)) ||
        ((dist0 < 0.0f) && (dist1 < 0.0f) && (dist2 < 0.0f))) {
        return false;
    }

    if (Math3D_TriLineIntersect(&tb->vtx[0], &tb->vtx[1], &tb->vtx[2], tb->plane.normal.x, tb->plane.normal.y,
                                tb->plane.normal.z, tb->plane.originDist, &ta->vtx[0], &ta->vtx[1], intersect, 0)) {
        return true;
    }
    if (Math3D_TriLineIntersect(&tb->vtx[0], &tb->vtx[1], &tb->vtx[2], tb->plane.normal.x, tb->plane.normal.y,
                                tb->plane.normal.z, tb->plane.originDist, &ta->vtx[1], &ta->vtx[2], intersect, 0)) {
        return true;
    }
    if (Math3D_TriLineIntersect(&tb->vtx[0], &tb->vtx[1], &tb->vtx[2], tb->plane.normal.x, tb->plane.normal.y,
                                tb->plane.normal.z, tb->plane.originDist, &ta->vtx[2], &ta->vtx[0], intersect, 0)) {
        return true;
    }
    if (Math3D_TriLineIntersect(&ta->vtx[0], &ta->vtx[1], &ta->vtx[2], ta->plane.normal.x, ta->plane.normal.y,
                                ta->plane.normal.z, ta->plane.originDist, &tb->vtx[0], &tb->vtx[1], intersect, 0)) {
        return true;
    }
    if (Math3D_TriLineIntersect(&ta->vtx[0], &ta->vtx[1], &ta->vtx[2], ta->plane.normal.x, ta->plane.normal.y,
                                ta->plane.normal.z, ta->plane.originDist, &tb->vtx[1], &tb->vtx[2], intersect, 0)) {
        return true;
    }
    if (Math3D_TriLineIntersect(&ta->vtx[0], &ta->vtx[1], &ta->vtx[2], ta->plane.normal.x, ta->plane.normal.y,
                                ta->plane.normal.z, ta->plane.originDist, &tb->vtx[2], &tb->vtx[0], intersect, 0)) {
        return true;
    }
    return false;
}

static s32 Math3D_TriChkPointParaY(Vec3f* v0, Vec3f* v1, Vec3f* v2, f32 ny, f32 z, f32 x) {
    if (IS_ZERO(ny)) {
        return false;
    }
    if (Math3D_TriChkPointParaYImpl(v0, v1, v2, z, x, 10.0f, 1.0f, ny)) {
        return true;
    }
    return false;
}
static s32 Math3D_TriChkPointParaX(Vec3f* v0, Vec3f* v1, Vec3f* v2, f32 nx, f32 y, f32 z) {
    if (IS_ZERO(nx)) {
        return false;
    }
    if (Math3D_TriChkPointParaXImpl(v0, v1, v2, y, z, 10.0f, 1.0f, nx)) {
        return true;
    }
    return false;
}
static s32 Math3D_TriChkPointParaZ(Vec3f* v0, Vec3f* v1, Vec3f* v2, f32 nx, f32 y, f32 z) {
    if (IS_ZERO(nx)) {
        return false;
    }
    if (Math3D_TriChkPointParaZImpl(v0, v1, v2, y, z, 10.0f, 1.0f, nx)) {
        return true;
    }
    return false;
}

s32 Math3D_TriLineIntersect(Vec3f* v0, Vec3f* v1, Vec3f* v2, f32 nx, f32 ny, f32 nz, f32 originDist, Vec3f* linePointA,
                            Vec3f* linePointB, Vec3f* intersect, s32 fromFront) {
    if (!Math3D_LineSegVsPlane(nx, ny, nz, originDist, linePointA, linePointB, intersect, fromFront)) {
        return false;
    }

    if (((nx == 0.0f) || Math3D_TriChkPointParaX(v0, v1, v2, nx, intersect->y, intersect->z)) &&
        ((ny == 0.0f) || Math3D_TriChkPointParaY(v0, v1, v2, ny, intersect->z, intersect->x)) &&
        ((nz == 0.0f) || Math3D_TriChkPointParaZ(v0, v1, v2, nz, intersect->x, intersect->y))) {
        return true;
    }

    CopyF32(&intersect->x, &linePointB->x);
    CopyF32(&intersect->y, &linePointB->y);
    CopyF32(&intersect->z, &linePointB->z);
    return false;
}

void Math3D_GetSphVsTriIntersectPoint(Spheref* sphere, TriNorm* tri, Vec3f* intersectPoint) {
    Vec3f sV0V1Center;
    Vec3f sSphereCenter;
    f32 dist;
    f32 splitRatio;

    sV0V1Center.x = (tri->vtx[0].x + tri->vtx[1].x) * 0.5f;
    sV0V1Center.y = (tri->vtx[0].y + tri->vtx[1].y) * 0.5f;
    sV0V1Center.z = (tri->vtx[0].z + tri->vtx[1].z) * 0.5f;
    CopyF32(&sSphereCenter.x, &sphere->center.x);
    CopyF32(&sSphereCenter.y, &sphere->center.y);
    CopyF32(&sSphereCenter.z, &sphere->center.z);
    dist = Math_Vec3f_DistXYZ(&sV0V1Center, &sSphereCenter);
    // Distance from the sphere's center to the center of the line formed from v0->v1
    if (IS_ZERO(dist)) {
        CopyF32(&intersectPoint->x, &sSphereCenter.x);
        CopyF32(&intersectPoint->y, &sSphereCenter.y);
        CopyF32(&intersectPoint->z, &sSphereCenter.z);
        return;
    }
    splitRatio = sphere->radius / dist;
    Math3D_LineSplitRatio(&sSphereCenter, &sV0V1Center, splitRatio, intersectPoint);
}

s32 Math3D_PointInSquare2D(f32 upperLeftX, f32 lowerRightX, f32 upperLeftY, f32 lowerRightY, f32 x, f32 y) {
    if ((upperLeftX <= x) && (x <= lowerRightX) && (upperLeftY <= y) && (y <= lowerRightY)) {
        return true;
    }
    return false;
}

static s32 Math3D_SphVsSphOverlapCenterDist(Spheref* sphereA, Spheref* sphereB, f32* overlapSize, f32* centerDist) {
    Vec3f diff;

    diff.x = sphereA->center.x - sphereB->center.x;
    diff.y = sphereA->center.y - sphereB->center.y;
    diff.z = sphereA->center.z - sphereB->center.z;

    *centerDist = sqrtf(SQ(diff.x) + SQ(diff.y) + SQ(diff.z));

    *overlapSize = ((sphereA->radius + sphereB->radius) - *centerDist);
    if (*overlapSize > 0.0001f) {
        return true;
    }

    *overlapSize = 0.0f;
    return false;
}

s32 Math3D_SphVsSphOverlap(Spheref* sphereA, Spheref* sphereB, f32* overlapSize) {
    f32 centerDist;

    return Math3D_SphVsSphOverlapCenterDist(sphereA, sphereB, overlapSize, &centerDist);
}

s32 Math3D_PointRelativeToCubeEdges(Vec3f* point, Vec3f* min, Vec3f* max) {
    s32 ret = 0;

    if ((-point->x + point->y) > (-min->x + max->y)) {
        ret |= 1;
    }

    if ((-point->x + point->y) < (-max->x + min->y)) {
        ret |= 2;
    }

    if ((point->x + point->y) > (max->x + max->y)) {
        ret |= 4;
    }

    if ((point->x + point->y) < (min->x + min->y)) {
        ret |= 8;
    }

    if ((-point->z + point->y) > (-min->z + max->y)) {
        ret |= 0x10;
    }

    if ((-point->z + point->y) < (-max->z + min->y)) {
        ret |= 0x20;
    }

    if ((point->z + point->y) > (max->z + max->y)) {
        ret |= 0x40;
    }

    if ((point->z + point->y) < (min->z + min->y)) {
        ret |= 0x80;
    }

    if ((-point->z + point->x) > (-min->z + max->x)) {
        ret |= 0x100;
    }

    if ((-point->z + point->x) < (-max->z + min->x)) {
        ret |= 0x200;
    }

    if ((point->z + point->x) > (max->z + max->x)) {
        ret |= 0x400;
    }

    if ((point->z + point->x) < (min->z + min->x)) {
        ret |= 0x800;
    }
    return ret;
}

#ifdef NON_MATCHING
// About 25 words off: the registers of the normal and the order of its products.
void Math3D_DefPlane(Vec3f* va, Vec3f* vb, Vec3f* vc, f32* nx, f32* ny, f32* nz, f32* originDist) {
    Vec3f normal;
    f32 normMagnitude;
    f32 normMagInv;

    Math3D_SurfaceNorm(va, vb, vc, &normal);
    normMagnitude = sqrtf(SQ(normal.x) + SQ(normal.y) + SQ(normal.z));
    if (!IS_ZERO(normMagnitude)) {
        normMagInv = 1.0f / normMagnitude;
        *nx = normal.x * normMagInv;
        *ny = normal.y * normMagInv;
        *nz = normal.z * normMagInv;
        *originDist = -((*nx * va->x) + (*ny * va->y) + (*nz * va->z));
    } else {
        *originDist = 0.0f;
        *nz = 0.0f;
        *ny = 0.0f;
        *nx = 0.0f;
    }
}
#endif

#ifdef NON_MATCHING
// 41 words off: the registers, and the products are taken in another order.
static s32 Math3D_PointInSph(Spheref* sphere, Vec3f* point) {
    if (Math_Vec3f_DistXYZ(&sphere->center, point) < sphere->radius) {
        return true;
    }

    return false;
}

s32 Math3D_LineVsSph(Spheref* sphere, Linef* line) {
    Vec3f sSphLinePerpendicularPoint;
    Vec3f lineDiff;
    f32 temp_f0_2;
    f32 lineLenSq;

    if ((Math3D_PointInSph(sphere, &line->a)) || (Math3D_PointInSph(sphere, &line->b))) {
        return true;
    }
    lineDiff.x = line->b.x - line->a.x;
    lineDiff.y = line->b.y - line->a.y;
    lineDiff.z = line->b.z - line->a.z;

    lineLenSq = SQ(lineDiff.x) + SQ(lineDiff.y) + SQ(lineDiff.z);
    if (IS_ZERO(lineLenSq)) {
        return false;
    }
    temp_f0_2 = ((((sphere->center.x - line->a.x) * lineDiff.x) + ((sphere->center.y - line->a.y) * lineDiff.y)) +
                 ((sphere->center.z - line->a.z) * lineDiff.z)) /
                lineLenSq;
    if ((temp_f0_2 < 0.0f) || (temp_f0_2 > 1.0f)) {
        return false;
    }

    sSphLinePerpendicularPoint.x = (lineDiff.x * temp_f0_2) + line->a.x;
    sSphLinePerpendicularPoint.y = (lineDiff.y * temp_f0_2) + line->a.y;
    sSphLinePerpendicularPoint.z = (lineDiff.z * temp_f0_2) + line->a.z;

    if ((SQ(sSphLinePerpendicularPoint.x - sphere->center.x) + SQ(sSphLinePerpendicularPoint.y - sphere->center.y) +
         SQ(sSphLinePerpendicularPoint.z - sphere->center.z)) <= SQ(sphere->radius)) {
        return true;
    }
    return false;
}
#endif
}
