/* armcc 5.04 b82 matched TU. */
/* FUN_002af84c (0x2AF84C): a vector of a length, a pitch and a yaw. Written from the game's code. */
#include "global.h"

static inline void SphToVec3f(Vec3f* dest, VecSph* sph) {
    f32 sinPitch;
    f32 cosPitch = Math_CosS(sph->pitch);
    f32 sinYaw;
    f32 cosYaw = Math_CosS(sph->yaw);
    sinPitch = Math_SinS(sph->pitch);
    sinYaw = Math_SinS(sph->yaw);
    dest->x = sph->r * (sinPitch * sinYaw);
    dest->y = sph->r * cosPitch;
    dest->z = sph->r * (sinPitch * cosYaw);
}

extern "C" {

void FUN_002af84c(Vec3f* dest, VecGeo* geo) {
    VecSph sph;
    sph.r = geo->r;
    sph.pitch = 0x4000 - geo->pitch;
    sph.yaw = geo->yaw;
    SphToVec3f(dest, &sph);
}
}
