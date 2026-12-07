/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Ctower_Rot/z_bg_ctower_rot.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's order of the
 * products: BgCtowerRot_DoorClose multiplies timer by the sine and cosine where mm multiplies them by timer. */
#include "game/actors/Bg_Ctower_Rot/z_bg_ctower_rot.h"

extern "C" {

void BgCtowerRot_DoorClose(BgCtowerRot* self, PlayState* play) {
    if (!Math_SmoothStepToF(&self->timer, 0.0f, 0.1f, 15.0f, 0.1f)) {
        if (self->dyna.actor.params == BGCTOWERROT_STONE_DOOR_MAIN) {
            Actor_PlaySfx(&self->dyna.actor, NA_SE_EV_STONEDOOR_STOP);
            CutsceneManager_Stop(self->dyna.actor.csId);
        }
        self->actionFunc = BgCtowerRot_DoorDoNothing;
    } else if (self->dyna.actor.params == BGCTOWERROT_STONE_DOOR_MAIN) {
        Actor_PlaySfx_Flagged(&self->dyna.actor, NA_SE_EV_STONE_STATUE_OPEN);
    }
    self->dyna.actor.world.pos.x =
        self->dyna.actor.home.pos.x + (self->timer * Math_SinS(self->dyna.actor.world.rot.y));
    self->dyna.actor.world.pos.z =
        self->dyna.actor.home.pos.z + (self->timer * Math_CosS(self->dyna.actor.world.rot.y));
}
}
