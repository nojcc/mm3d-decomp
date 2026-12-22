/* armcc 5.04 b82 matched TU. */
/* FUN_0023a404 (0x23A404): the height of a collision polygon's plane over a point. Written from the game's code. */
#include "global.h"

#define SHT_MAX 32767.0f // mm's

typedef struct Unk23A404 {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ Vec3s normal;
    /* 0x10 */ f32 dist;
} Unk23A404;

extern "C" {

f32 FUN_0023a404(Unk23A404* poly, f32 x, f32 z) {
    return (poly->dist + (poly->normal.x * x + poly->normal.z * z) * (1.0f / SHT_MAX)) /
           (-poly->normal.y * (1.0f / SHT_MAX));
}
}
