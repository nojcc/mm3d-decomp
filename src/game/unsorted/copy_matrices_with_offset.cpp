/* armcc 5.04 b82 matched TU. */
/* FUN_005edf74 (0x5EDF74): copies the matrices it is asked for, moved by an offset if there is one. Written from the
 * game's code. */
#include "global.h"

struct Unk5EDF74 {
    /* 0x00 */ char unk_00[0x24];
    /* 0x24 */ MtxF* mtxs;
};

extern "C" {

void FUN_005edf74(Unk5EDF74* self, MtxF* dst, s32 count, s16* indices, Vec3f* offset) {
    s32 i;

    if (offset->x == 0.0f && offset->y == 0.0f && offset->z == 0.0f) {
        for (i = 0; i < count; i++) {
            FUN_001fe8a0(&dst[i], &self->mtxs[indices[i]]);
        }
    } else {
        for (i = 0; i < count; i++) {
            FUN_0020bba4(&dst[i], &self->mtxs[indices[i]], offset);
        }
    }
}
}
