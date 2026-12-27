/* armcc 5.04 b82. ObjMine_GetUnitVec3f is NON_MATCHING: see the comment on it. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Obj_Mine/z_obj_mine.c. Function bodies as mm's. */
#include "game/actors/Obj_Mine/z_obj_mine.h"

extern "C" {

#ifdef NON_MATCHING
// 6 words off. It matches with the reciprocal held in a local that mm does not have, which is steering (CONTRIBUTING
// section 6).
s32 ObjMine_GetUnitVec3f(Vec3f* src, Vec3f* dst) {
    f32 magnitude = Math3D_Vec3fMagnitude(src);
    f32 invMagnitude;

    if (magnitude < 0.001f) {
        return false;
    }

    dst->x = src->x * (1.0f / magnitude);
    dst->y = src->y * (1.0f / magnitude);
    dst->z = src->z * (1.0f / magnitude);
    return true;
}
#endif
}
