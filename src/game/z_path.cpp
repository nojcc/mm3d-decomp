/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/code/z_path.c. Function bodies unchanged. Path_CopyLastPoint has no copy in the game and is left out. */
#include "global.h"

extern "C" {

Path* Path_GetByIndex(PlayState* play, s16 index, s16 indexNone) {
    Path* path;

    if (index != indexNone) {
        path = &play->setupPathList[index];
    } else {
        path = NULL;
    }

    return path;
}

f32 Path_OrientAndGetDistSq(Actor* actor, Path* path, s16 waypoint, s16* yaw) {
    f32 dx;
    f32 dz;
    Vec3s* pointPos;

    if (path == NULL) {
        return -1.0f;
    }

    pointPos = (Vec3s*)Lib_SegmentedToVirtual(path->points);
    pointPos = &pointPos[waypoint];

    dx = pointPos->x - actor->world.pos.x;
    dz = pointPos->z - actor->world.pos.z;

    *yaw = Math_Atan2S(dx, dz);

    return SQ(dx) + SQ(dz);
}

} // extern "C"
