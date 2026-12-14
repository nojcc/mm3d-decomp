/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Test3/z_en_test3.c. EnTest3_HandleSchedule_TurnToMailCarrier, in its own file
 * so the schedule table in z_en_test3.cpp keeps its pointer. `this` is `self`. */
#include "game/actors/En_Test3/z_en_test3.h"

extern "C" {

s32 EnTest3_HandleSchedule_TurnToMailCarrier(EnTest3* self, PlayState* play) {
    Math_ScaledStepToS(&self->player.actor.shape.rot.y, self->player.actor.home.rot.y, 0x320);
    self->player.yaw = self->player.actor.shape.rot.y;
    return false;
}
}
