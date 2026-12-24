/* armcc 5.04 b82 matched TU. */
/* FUN_002bdf0c (0x2BDF0C): passes a copy of the point to FUN_002bdf58 and copies the result back. Written from the
 * game's code. */
#include "global.h"

typedef struct Unk2BDF0C {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ char unk_0C[0x1C];
} Unk2BDF0C;

extern "C" {

s32 FUN_002bdf0c(void* a, void* b, Vec3f* pos) {
    Unk2BDF0C work;
    s32 ret;

    CopyF32(&work.pos.x, &pos->x);
    CopyF32(&work.pos.y, &pos->y);
    CopyF32(&work.pos.z, &pos->z);
    ret = FUN_002bdf58(a, b, &work);
    CopyF32(&pos->x, &work.pos.x);
    CopyF32(&pos->y, &work.pos.y);
    CopyF32(&pos->z, &work.pos.z);
    return ret;
}
}
