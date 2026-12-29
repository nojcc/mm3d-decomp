/* armcc 5.04 b82 matched TU. */
/* FUN_0040ce5c (0x40CE5C): a point's signed distance from a collision triangle's plane. Written from the game's code.
 */
#include "global.h"

extern "C" {

f32 FUN_0040ce5c(CollisionPoly* poly, Vec3f* pos) {
    return (poly->normal.x * pos->x + poly->normal.y * pos->y + poly->normal.z * pos->z) * (1.0f / 32767.0f) +
           poly->dist;
}
}
