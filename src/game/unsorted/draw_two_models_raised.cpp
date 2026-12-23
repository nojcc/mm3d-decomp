/* armcc 5.04 b82 matched TU. */
/* FUN_00496218 (0x496218): draws two models, the second a little higher. Written from the game's code. */
#include "global.h"

typedef struct Unk496218 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ void* model;
    /* 0x1FC */ void* model2;
} Unk496218;

extern "C" {

static inline void Mtx_Translate(MtxF* mtx, f32 x, f32 y, f32 z) {
    Vec3f v;

    v.x = x;
    v.y = y;
    v.z = z;
    FUN_0020bba4(mtx, mtx, &v);
}

void FUN_00496218(Unk496218* self, PlayState* play) {
    FUN_001fe898(self->model, &self->actor.modelMtx);
    FUN_0020a898(self->model, 0);
    Mtx_Translate(&self->actor.modelMtx, 0.0f, 0.1f, 0.0f);
    FUN_001fe898(self->model2, &self->actor.modelMtx);
    FUN_0020a898(self->model2, 0);
}
}
