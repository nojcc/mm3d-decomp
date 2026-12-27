/* armcc 5.04 b82 matched TU. */
/* FUN_002a14f4 (0x2A14F4): sets the height of a position to the floor between the heights of three points of a path.
 * Written from the game's code. */
#include "global.h"
#include "copy_vec3f.h"

extern "C" {

void FUN_002a14f4(PlayState* play, Path* path, s32 waypoint, Vec3f* pos) {
    Vec3s* points = (Vec3s*)Lib_SegmentedToVirtual(path->points);
    Vec3f posA;
    Vec3f posB;
    Vec3f posResult;
    CollisionPoly* outPoly = NULL;
    s32 bgId = 0;
    s16 max;
    s16 min;

    max = min = points[waypoint - 2].y;
    if (points[waypoint - 1].y > max) {
        max = points[waypoint - 1].y;
    }
    if (points[waypoint - 1].y < min) {
        min = points[waypoint - 1].y;
    }
    if (points[waypoint].y > max) {
        max = points[waypoint].y;
    }
    if (points[waypoint].y < min) {
        min = points[waypoint].y;
    }
    max += 30;
    min -= 30;
    CopyVec3f(&posA, pos);
    CopyVec3f(&posB, pos);
    posA.y = max;
    posB.y = min;
    if (BgCheck_EntityLineTest1(&play->colCtx, &posA, &posB, &posResult, &outPoly, 1, 1, 1, 1, &bgId)) {
        CopyF32(&pos->y, &posResult.y);
    }
}
}
