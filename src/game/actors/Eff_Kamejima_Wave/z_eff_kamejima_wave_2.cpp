/* armcc 5.04 b82 matched TU. */
/* EffKamejimaWave_Draw (0x4E9868): EffKamejimaWave_Draw: draws its model wider and taller. Written from the game's
 * code. */
#include "global.h"
#include "game/actors/Eff_Kamejima_Wave/z_eff_kamejima_wave.h"

static inline void Matrix_ScaleBy(MtxF* mtx, f32 x, f32 y, f32 z) {
    mtx->mf[0][0] *= x;
    mtx->mf[1][0] *= x;
    mtx->mf[2][0] *= x;
    mtx->mf[0][1] *= y;
    mtx->mf[1][1] *= y;
    mtx->mf[2][1] *= y;
    mtx->mf[0][2] *= z;
    mtx->mf[1][2] *= z;
    mtx->mf[2][2] *= z;
}

extern "C" {

void EffKamejimaWave_Draw(Actor* thisx, PlayState* play) {
    EffKamejimaWave* self = (EffKamejimaWave*)thisx;
    MtxF mtx;

    FUN_001fe8a0(&mtx, &self->actor.modelMtx);
    Matrix_ScaleBy(&mtx, 6.0f, 5.0f, 5.0f);
    FUN_001fe898(self->model, &mtx);
    FUN_0020a898(self->model, 0);
}
}
