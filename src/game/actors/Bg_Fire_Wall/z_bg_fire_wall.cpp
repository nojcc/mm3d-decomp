/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Bg_Fire_Wall/z_bg_fire_wall.c. Function bodies unchanged but for `this`, which is `self` in
 * C++ as in zeldaret/oot3d. */
#include "game/actors/Bg_Fire_Wall/z_bg_fire_wall.h"

extern "C" {

void func_809AC970(BgFireWall* self, PlayState* play) {
    if (Math_StepToF(&self->actor.scale.y, 0.005f, self->unk_20C)) {
        Actor_Kill(&self->actor);
    }
}

void func_809AC68C(BgFireWall* self, PlayState* play) {
    if (self->timer != 0) {
        self->timer--;
    }
    if (self->timer == 0) {
        self->actionFunc = func_809AC6C0;
    }
}
}
