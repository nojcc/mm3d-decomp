/* armcc 5.04 b82 matched TU. */
/* From zeldaret/oot3d (https://github.com/zeldaret/oot3d, CC0-1.0),
 * commit 3a4fc4f9f99711d7935be6e21956f01e4fb8566b, src/game/z_lib.cpp.
 * Function bodies unchanged: Math_Vec3f_Copy, Math_Vec3s_ToVec3f. */
#include "global.h"

extern "C" {

void Math_Vec3f_Copy(Vec3f* dest, Vec3f* src) {
    *dest = *src;
}

void Math_Vec3s_ToVec3f(Vec3f* dest, Vec3s* src) {
    dest->x = static_cast<f32>(src->x);
    dest->y = static_cast<f32>(src->y);
    dest->z = static_cast<f32>(src->z);
}

}
