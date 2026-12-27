/* armcc 5.04 b82 matched TU. */
/* EffKamejimaWave_Draw (0x4E9868): EffKamejimaWave_Draw: draws its model wider and taller. Written from the game's
 * code. */
#include "global.h"
#include "game/actors/Eff_Kamejima_Wave/z_eff_kamejima_wave.h"

extern "C" {

void EffKamejimaWave_Draw(Actor* thisx, PlayState* play) {
    EffKamejimaWave* self = (EffKamejimaWave*)thisx;
    MtxF mtx;

    FUN_001fe8a0(&mtx, &self->actor.modelMtx);
    Mtx_Scale(&mtx, 6.0f, 5.0f, 5.0f);
    FUN_001fe898(self->model, &mtx);
    FUN_0020a898(self->model, 0);
}
}
