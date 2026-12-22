/* armcc 5.04 b82 matched TU. */
/* FUN_00219a90 (0x219A90): copies the Vec3f its third argument points to into entry N of the array at +0x12BEC, when N
 * is not negative. The game copies through core registers, so the copies are CopyF32. Written from the game's code. */
#include "global.h"

typedef struct Unk219A90 {
    /* 0x0 */ char unk_0[0x12BEC];
    /* 0x12BEC */ Vec3f unk_12BEC[1];
} Unk219A90;

extern "C" {

void FUN_00219a90(Unk219A90* self, s32 index, Vec3f* pos) {
    if (index > -1) {
        Vec3f* dst = &self->unk_12BEC[index];

        CopyF32(&dst->x, &pos->x);
        CopyF32(&dst->y, &pos->y);
        CopyF32(&dst->z, &pos->z);
    }
}
}
