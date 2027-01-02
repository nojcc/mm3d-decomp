/* armcc 5.04 b82 matched TU. */
/* FUN_003f20a8 (0x3F20A8): the grotto hole's draw. It draws the model at the actor's matrix and then the effect at
 * +0x258 at the same position. Written from the game's code.
 * CopyF32 copies each translation float, which the game copies with ldr and str (0x3F2160). */
#include "game/actors/Door_Ana/z_door_ana.h"

extern "C" {

void FUN_003f20a8(Actor* thisx, PlayState* play) {
    DoorAna* self = (DoorAna*)thisx;
    Mtx34 mtx(self->actor.modelMtx);

    if (self->model != NULL) {
        FUN_001fe898(self->model, &mtx);
        FUN_0020a898(self->model, 0);

        if (self->unk_258.unk_4) {
            Mtx34 effectMtx(Mtx34::Identity());

            CopyF32(&effectMtx.mf[0][3], &mtx.mf[0][3]);
            CopyF32(&effectMtx.mf[1][3], &mtx.mf[1][3]);
            CopyF32(&effectMtx.mf[2][3], &mtx.mf[2][3]);
            FUN_005ef304(&self->unk_258, &effectMtx);
        }
    }
}
}
