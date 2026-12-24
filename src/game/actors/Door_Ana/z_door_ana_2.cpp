/* armcc 5.04 b82 matched TU. */
/* FUN_0038db98 (0x38DB98): the grotto hole's destroy, from its profile: frees the cylinder of a hidden hole a bomb
 * opens, the block at +0x258 and the model. Written from the game's code. */
#include "z_door_ana.h"

extern "C" {

void FUN_0038db98(Actor* thisx, PlayState* play) {
    DoorAna* self = (DoorAna*)thisx;

    if (DOORANA_GET_TYPE(&self->actor) == DOORANA_TYPE_HIDDEN_BOMB) {
        Collider_DestroyCylinder(play, &self->bombCollider);
    }
    FUN_005ef2bc(self->unk_258);
    FUN_004d196c(thisx, &self->model, NULL);
}
}
