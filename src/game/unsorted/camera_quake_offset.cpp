/* armcc 5.04 b82 matched TU. */
/* FUN_0061bb2c (0x61BB2C): as mm's Camera_GetQuakeOffset: copies a camera's quake offset. Written from the game's
 * code. CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "global.h"

extern "C" {

void FUN_0061bb2c(Vec3f* dest, Camera* camera) {
    CopyF32(&dest->x, &camera->quakeOffset.x);
    CopyF32(&dest->y, &camera->quakeOffset.y);
    CopyF32(&dest->z, &camera->quakeOffset.z);
}
}
