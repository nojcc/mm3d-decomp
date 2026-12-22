/* armcc 5.04 b82 matched TU. */
/* FUN_00500314 (0x500314): draws the organ's two models at the actor's matrix. Written from the game's code.
 */
#include "game/actors/Bg_Ctower_Gear/z_bg_ctower_gear.h"

extern "C" {

void FUN_00500314(Actor* thisx, PlayState* play) {
    BgCtowerGear* self = (BgCtowerGear*)thisx;

    if (self->model != NULL) {
        FUN_001fe898(self->model, &self->dyna.actor.modelMtx);
        FUN_0020a898(self->model, 0);
    }
    if (self->model2 != NULL) {
        FUN_001fe898(self->model2, &self->dyna.actor.modelMtx);
        FUN_0020a898(self->model2, 0);
    }
}
}
