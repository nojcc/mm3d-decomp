/* armcc 5.04 b82 matched TU. */
/* FUN_00498ea0 (0x498EA0): draws its seven models, the second one 1600 units up. Written from the game's code. */
#include "global.h"

typedef struct Unk498EA0 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ void* models[7];
} Unk498EA0;
static inline void Matrix_TranslateBy(MtxF* mtx, f32 x, f32 y, f32 z) {
    Vec3f offset;

    offset.x = x;
    offset.y = y;
    offset.z = z;
    FUN_0020bba4(mtx, mtx, &offset);
}

extern "C" {

void FUN_00498ea0(Actor* thisx) {
    Unk498EA0* self = (Unk498EA0*)thisx;

    Mtx34 mtx(self->actor.modelMtx);

    Matrix_TranslateBy(&mtx, 0.0f, 1600.0f, 0.0f);
    FUN_001fe898(self->models[0], &self->actor.modelMtx);
    FUN_0020a898(self->models[0], 0);
    FUN_001fe898(self->models[1], &mtx);
    FUN_0020a898(self->models[1], 0);
    FUN_001fe898(self->models[2], &self->actor.modelMtx);
    FUN_0020a898(self->models[2], 0);
    FUN_001fe898(self->models[3], &self->actor.modelMtx);
    FUN_0020a898(self->models[3], 0);
    FUN_001fe898(self->models[4], &self->actor.modelMtx);
    FUN_0020a898(self->models[4], 0);
    FUN_001fe898(self->models[5], &self->actor.modelMtx);
    FUN_0020a898(self->models[5], 0);
    FUN_001fe898(self->models[6], &self->actor.modelMtx);
    FUN_0020a898(self->models[6], 0);
}
}
