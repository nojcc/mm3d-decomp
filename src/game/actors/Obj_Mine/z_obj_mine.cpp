/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Obj_Mine/z_obj_mine.c. Function body as mm's but for the reciprocal, which is computed once
 * into invMagnitude for the three products, as decomp-permuter's temp-for-expression pass found. */
#include "game/actors/Obj_Mine/z_obj_mine.h"

extern "C" {

s32 ObjMine_GetUnitVec3f(Vec3f* src, Vec3f* dst) {
    f32 magnitude = Math3D_Vec3fMagnitude(src);
    f32 invMagnitude;

    if (magnitude < 0.001f) {
        return false;
    }

    invMagnitude = 1.0f / magnitude;
    dst->x = src->x * invMagnitude;
    dst->y = src->y * invMagnitude;
    dst->z = src->z * invMagnitude;
    return true;
}
}
