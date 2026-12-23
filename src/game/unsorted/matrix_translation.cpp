/* armcc 5.04 b82 matched TU. */
/* FUN_0015a714 (0x15A714): returns the position in the matrix at +0xE0. Written from the game's code. */
#include "global.h"

typedef struct Unk15A714 {
    /* 0x00 */ char unk_00[0xE0];
    /* 0xE0 */ MtxF mtx;
} Unk15A714;

extern "C" {

Vec3f FUN_0015a714(Unk15A714* self) {
    Vec3f pos;

    pos.x = self->mtx.mf[0][3];
    pos.y = self->mtx.mf[1][3];
    pos.z = self->mtx.mf[2][3];
    return pos;
}
}
