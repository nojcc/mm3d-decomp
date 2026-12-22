/* armcc 5.04 b82 matched TU. */
/* FUN_00612778 (0x612778): transforms a copy of the vector its first argument points to by the matrix in its third, and
 * stores its x and y in its second. Written from the game's code. */
#include "global.h"

typedef struct Unk612778Vec2 {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Unk612778Vec2;

extern "C" {

void FUN_00612778(Vec3f* src, Unk612778Vec2* dest, MtxF* mtx) {
    Vec3f v = *src;

    FUN_00224540(&v, mtx, &v);
    CopyF32(&dest->x, &v.x);
    CopyF32(&dest->y, &v.y);
}
}
