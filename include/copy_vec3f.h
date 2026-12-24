// CopyVec3f: a Vec3f copied through core registers, as three CopyF32 in one inline function. Some of the game's code is
// only reproduced by copying the whole vector this way, and some only by three separate CopyF32 (CONTRIBUTING section
// 6, the float-copy exception). It is not in functions.h because several files have a helper of the same name.
#ifndef MM3D_COPY_VEC3F_H
#define MM3D_COPY_VEC3F_H

#include "global.h"

static inline void CopyVec3f(Vec3f* dst, const Vec3f* src) {
    CopyF32(&dst->x, &src->x);
    CopyF32(&dst->y, &src->y);
    CopyF32(&dst->z, &src->z);
}

#endif
