/* armcc 5.04 b82 matched TU. */
/* From zeldaret/oot3d (https://github.com/zeldaret/oot3d, CC0-1.0),
 * commit 3a4fc4f9f99711d7935be6e21956f01e4fb8566b, src/game/z_lib.cpp.
 * Function bodies unchanged: Math_Vec3f_Copy, Math_Vec3s_ToVec3f; Math_Vec3f_DistXZ and Math_Vec3f_Yaw
 * from include/z3Dmath.hpp, where they are inline. Math_Vec3f_Pitch is MM's (zeldaret/mm,
 * src/code/z_lib.c). */
#include "global.h"

extern "C" {

f32 Math_Vec3f_DistXZ(Vec3f* a, Vec3f* b) {
    f32 dx = b->x - a->x;
    f32 dz = b->z - a->z;

    return __sqrtf(SQ(dx) + SQ(dz));
}

s16 Math_Vec3f_Yaw(Vec3f* a, Vec3f* b) {
    f32 dx = b->x - a->x;
    f32 dz = b->z - a->z;

    return Math_Atan2S(dz, dx);
}

s16 Math_Vec3f_Pitch(Vec3f* a, Vec3f* b) {
    return Math_Atan2S(Math_Vec3f_DistXZ(a, b), a->y - b->y);
}

void Math_Vec3f_Copy(Vec3f* dest, Vec3f* src) {
    *dest = *src;
}

void Math_Vec3s_ToVec3f(Vec3f* dest, Vec3s* src) {
    dest->x = static_cast<f32>(src->x);
    dest->y = static_cast<f32>(src->y);
    dest->z = static_cast<f32>(src->z);
}

}
