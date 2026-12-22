/* armcc 5.04 b82 matched TU. */
/* FUN_0040ce5c (0x40CE5C): a point's signed distance from a collision triangle's plane. Written from the game's code.
 */
#include "global.h"

struct Unk40CE5C {
    /* 0x00 */ char unk_00[8];
    /* 0x08 */ Vec3s normal;
    /* 0x0E */ s16 pad;
    /* 0x10 */ f32 dist;
}; // size = 0x14

extern "C" {

f32 FUN_0040ce5c(Unk40CE5C* poly, Vec3f* pos) {
    return (poly->normal.x * pos->x + poly->normal.y * pos->y + poly->normal.z * pos->z) * (1.0f / 32767.0f) +
           poly->dist;
}
}
