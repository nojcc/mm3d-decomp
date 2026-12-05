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
