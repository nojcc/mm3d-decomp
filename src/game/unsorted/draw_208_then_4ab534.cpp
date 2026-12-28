/* armcc 5.04 b82 matched TU. */
/* FUN_004ab500 (0x4AB500): draws the model at +0x208 with the matrix at +0x14C, then calls FUN_004ab534. Written from
 * the game's code. */
#include "global.h"
#include "game/actors/Oceff_Storm/z_oceff_storm.h"

extern "C" {

void FUN_004ab500(OceffStorm* self, PlayState* play) {
    FUN_001fe898(self->model, &self->actor.modelMtx);
    FUN_0020a898(self->model, 1);
    FUN_004ab534(&self->actor, play);
}
}
