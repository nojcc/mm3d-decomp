/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/sys_math3d.c.
 * Math3D_CylVsCylOverlapCenterDist (0x4A7EFC), which CollisionCheck_AC_CylVsCyl calls at 0x503D64. MM3D's:
 * - the arguments are float cylinders (Cylinderf), so the positions are copied with Math_Vec3f_Copy (0x4A7F1C,
 * 0x4A7F40) and radius, yShift and height through core registers, so CopyF32 (0x4A7F20 to 0x4A7F58);
 * - the two copies are on the stack, not static (0x4A7F04, 0x4A7F18);
 * - the second height test compares the first cylinder's bottom with the second's top (0x4A7FD0), so it is written that
 *   way round, where mm writes the second's top first. */
#include "global.h"

extern "C" {

s32 Math3D_CylVsCylOverlapCenterDist(Cylinderf* ca, Cylinderf* cb, f32* overlapSize, f32* centerDist) {
    Cylinderf caf;
    Cylinderf cbf;

    Math_Vec3f_Copy(&caf.pos, &ca->pos);
    CopyF32(&caf.radius, &ca->radius);
    CopyF32(&caf.yShift, &ca->yShift);
    CopyF32(&caf.height, &ca->height);

    Math_Vec3f_Copy(&cbf.pos, &cb->pos);
    CopyF32(&cbf.radius, &cb->radius);
    CopyF32(&cbf.yShift, &cb->yShift);
    CopyF32(&cbf.height, &cb->height);

    *centerDist = sqrtf(SQ(caf.pos.x - cbf.pos.x) + SQ(caf.pos.z - cbf.pos.z));

    // The combined radii are within the xz distance
    if ((caf.radius + cbf.radius) < *centerDist) {
        return false;
    }

    // top of ca < bottom of cb or bottom of ca > top of cb
    if ((((caf.pos.y + caf.yShift) + caf.height) < (cbf.pos.y + cbf.yShift)) ||
        ((caf.pos.y + caf.yShift) > ((cbf.pos.y + cbf.yShift) + cbf.height))) {
        return false;
    }

    *overlapSize = caf.radius + cbf.radius - *centerDist;
    return true;
}
}
