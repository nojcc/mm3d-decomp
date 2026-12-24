/* armcc 5.04 b82 matched TU. */
/* FUN_00313b64 (0x313B64): sets the speed to 2 / 3 and the function at +0x254 to func_809A48AC. Written from the game's
 * code. */
#include "game/actors/Obj_Toge/z_obj_toge.h"

extern "C" {

void FUN_00313b64(ObjToge* self) {
    self->actor.speed = 2.0f / 3;
    self->actionFunc = func_809A48AC;
}

// 0x3B3CD8, mm's ObjToge_Destroy by the destroy slot of the actor's profile (0x68C8A0); MM3D's frees the model too.
void FUN_003b3cd8(Actor* thisx, PlayState* play) {
    ObjToge* self = (ObjToge*)thisx;

    Collider_DestroyCylinder(play, &self->collider);
    FUN_004d196c(self, &self->model, NULL);
}
}
