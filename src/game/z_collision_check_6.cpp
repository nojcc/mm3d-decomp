/* armcc 5.04 b82. */
/* Collider_SetCylinderPosition. The list's counterpart is Math_Vec3s_ToVec3f; the bytes copy a Vec3s into the
 * cylinder's position. In its own unit so the matched functions in the other collision units stay as they are. */
#include "global.h"

extern "C" {

void Collider_SetCylinderPosition(ColliderCylinder* cyl, Vec3s* pos) {
    cyl->dim.pos.x = pos->x;
    cyl->dim.pos.y = pos->y;
    cyl->dim.pos.z = pos->z;
}
}
