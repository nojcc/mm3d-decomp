/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Lift_Nuts/z_en_lift_nuts.c.
 * EnLiftNuts_Move. Its own file, so the other units' statics stay inlined.
 * MM3D's: the y step is gravity times 2/3, and reaching the waypoint stores
 * EnLiftNuts_MovePlayerToActor. */
#include "game/actors/En_Lift_Nuts/z_en_lift_nuts.h"

extern "C" {

void EnLiftNuts_Move(EnLiftNuts* self, PlayState* play) {
    f32 dist;

    Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.home.rot.y, 10, 0x1000, 0x500);
    dist = Math_Vec3f_StepTo(&self->actor.world.pos, &self->waypointPos, self->actor.speed);
    self->actor.world.pos.y += self->actor.gravity * (2.0f / 3.0f);
    if (dist == 0.0f) {
        self->actionFunc = EnLiftNuts_MovePlayerToActor;
    }
}
}
