/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Door/z_en_door.c.
 * EnDoor_OpenScheduleActor, the action FUN_00589d30 (where mm has EnDoor_Idle) sets. `this` is `self`. */
#include "game/actors/En_Door/z_en_door.h"

extern "C" {

void EnDoor_OpenScheduleActor(EnDoor* self, PlayState* play) {
    s32 direction;

    if (self->openTimer != 0) {
        if (self->openTimer >= 0) {
            direction = 1;
        } else {
            direction = -1;
        }
        if (Math_ScaledStepToS(&self->actor.world.rot.y, direction * 0x3E80, 0x7D0)) {
            FUN_00228510(&self->openTimer, 0, 1);
        }
    } else {
        if (Math_ScaledStepToS(&self->actor.world.rot.y, 0, 0x7D0)) {
            self->actionFunc = FUN_00589d30;
            Actor_PlaySfx(&self->actor, NA_SE_EV_AUTO_DOOR_CLOSE);
        }
    }
}
}
