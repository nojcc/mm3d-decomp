/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/code/z_camera.c. Camera_BgCheck, in its own unit so the callers in the other camera units are not
 * inlined into. `*to = intersect` is three CopyF32: the game copies the hit through core registers.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "global.h"

extern "C" {

s32 Camera_BgCheck(Camera* camera, Vec3f* from, Vec3f* to) {
    CollisionContext* colCtx = &camera->play->colCtx;
    Vec3f intersect;
    s32 bgId;
    CollisionPoly* poly = NULL;

    if (BgCheck_CameraLineTest1(colCtx, from, to, &intersect, &poly, true, true, true, -1, &bgId)) {
        CopyF32(&to->x, &intersect.x);
        CopyF32(&to->y, &intersect.y);
        CopyF32(&to->z, &intersect.z);
        return true;
    }
    return false;
}
}
