/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Obj_Oshihiki/z_obj_oshihiki.c. ObjOshihiki_SetupFall, in its own unit. `this` is `self`.
 * The stores are in Grezzo's order, not mm's. */
#include "game/actors/Obj_Oshihiki/z_obj_oshihiki.h"

extern "C" {

void ObjOshihiki_SetupFall(ObjOshihiki* self, PlayState* play) {
    self->stateFlags |= PUSHBLOCK_SETUP_FALL;
    self->dyna.actor.gravity = -1.0f;
    self->dyna.actor.velocity.x = self->dyna.actor.velocity.y = self->dyna.actor.velocity.z = 0.0f;
    ObjOshihiki_SetGround(self, play);
    self->actionFunc = ObjOshihiki_Fall;
}
}
