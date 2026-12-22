/* armcc 5.04 b82 matched TU. */
/* FUN_00311314 (0x311314): MM3D's action for Deku Flower platforms with no switch to wait for (include in
 * z_obj_raillift.h): switches to ObjRaillift_Move once the player stands on the platform or on the actor it holds.
 * Written from the game's code. */
#include "game/actors/Obj_Raillift/z_obj_raillift.h"

extern "C" {

void FUN_00311314(ObjRaillift* self, PlayState* play) {
    if (FUN_004ec7dc(&self->dyna) || FUN_004ec7dc((DynaPolyActor*)self->dyna.actor.child)) {
        self->actionFunc = ObjRaillift_Move;
    }
}
}
