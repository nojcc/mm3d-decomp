/* armcc 5.04 b82 matched TU. */
/* FUN_0026b70c (0x26B70C): moves the limb 0 by the vector at +0x61C. Written from the game's code. */
#include "global.h"

typedef struct Unk26B70C {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x424];
    /* 0x61C */ Vec3f unk_61C;
} Unk26B70C;

extern "C" {

static inline void Mtx_Translate(MtxF* mtx, f32 x, f32 y, f32 z) {
    Vec3f v;

    v.x = x;
    v.y = y;
    v.z = z;
    FUN_0020bba4(mtx, mtx, &v);
}

s32 FUN_0026b70c(PlayState* play, s32 limbIndex, MtxF* mtx, Unk26B70C* self) {
    if (limbIndex == 0) {
        Mtx_Translate(mtx, self->unk_61C.x, self->unk_61C.y, self->unk_61C.z);
    }
    return 0;
}
}
