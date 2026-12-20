/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_olib.c.
 * Function bodies unchanged but OLib_AddVecGeoToVec3f's: MM3D's writes the sum through a dest pointer where mm returns
 * it by value. OLib_VecSphToVec3f and OLib_VecGeoToVec3f are static: MM3D inlines them there. */
#include "global.h"

extern "C" {

f32 OLib_ClampMaxDist(f32 val, f32 max) {
    if (val < 0.0f) {
        return CLAMP_MIN(val, -max);
    } else {
        return CLAMP_MAX(val, max);
    }
}

f32 OLib_Vec3fDist(Vec3f* a, Vec3f* b) {
    f32 dx = a->x - b->x;
    f32 dy = a->y - b->y;
    f32 dz = a->z - b->z;

    return sqrtf(SQ(dx) + SQ(dy) + SQ(dz));
}

f32 OLib_Vec3fDistXZ(Vec3f* a, Vec3f* b) {
    return sqrtf(SQ(a->x - b->x) + SQ(a->z - b->z));
}

VecGeo OLib_Vec3fToVecGeo(Vec3f* vec) {
    VecSph sph = OLib_Vec3fToVecSph(vec);

    sph.pitch = 0x4000 - sph.pitch;

    return sph;
}

VecGeo OLib_Vec3fDiffToVecGeo(Vec3f* a, Vec3f* b) {
    Vec3f diff;

    diff.x = b->x - a->x;
    diff.y = b->y - a->y;
    diff.z = b->z - a->z;

    return OLib_Vec3fToVecGeo(&diff);
}

static Vec3f OLib_VecSphToVec3f(VecSph* sph) {
    Vec3f v;
    f32 sinPitch;
    f32 cosPitch = Math_CosS(sph->pitch);
    f32 sinYaw;
    f32 cosYaw = Math_CosS(sph->yaw);

    sinPitch = Math_SinS(sph->pitch);
    sinYaw = Math_SinS(sph->yaw);

    v.x = sph->r * sinPitch * sinYaw;
    v.y = sph->r * cosPitch;
    v.z = sph->r * sinPitch * cosYaw;

    return v;
}

static Vec3f OLib_VecGeoToVec3f(VecGeo* geo) {
    VecSph sph;

    sph.r = geo->r;
    sph.pitch = 0x4000 - geo->pitch;
    sph.yaw = geo->yaw;

    return OLib_VecSphToVec3f(&sph);
}

void OLib_AddVecGeoToVec3f(Vec3f* dest, Vec3f* a, VecGeo* geo) {
    Vec3f b = OLib_VecGeoToVec3f(geo);

    dest->x = a->x + b.x;
    dest->y = a->y + b.y;
    dest->z = a->z + b.z;
}
}
