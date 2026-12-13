/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Lift_Nuts/z_en_lift_nuts.c.
 * MM3D's: the stick magnitudes are 10, 85 and 90 (mm's 10, 40 and 80), each times 2/3.
 * isOverrideInputOn and overrideInput are PlayState fields (include/z3Dplay.h). */
#include "game/actors/En_Lift_Nuts/z_en_lift_nuts.h"

extern "C" {

void EnLiftNuts_MovePlayerToActor(EnLiftNuts* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    f32 distXZ;
    f32 controlStickMagnitude;
    s16 controlStickAngle;
    s16 yaw;
    s16 yawDiff;

    yaw = self->actor.yawTowardsPlayer - 0x8000;
    controlStickAngle = Math_Vec3f_Yaw(&player->actor.world.pos, &self->actor.home.pos);
    yawDiff = controlStickAngle - yaw;
    distXZ = Math_Vec3f_DistXZ(&player->actor.world.pos, &self->actor.home.pos);

    if (self->actor.xzDistToPlayer < distXZ) {
        if (ABS_ALT(yawDiff) < 0x2000) {
            controlStickAngle = (yawDiff > 0) ? (controlStickAngle + 0x2000) : (controlStickAngle - 0x2000);
        }
    }

    if (distXZ < 5.0f) {
        controlStickMagnitude = 10.0f;
    } else if (distXZ < 30.0f) {
        controlStickMagnitude = 85.0f;
    } else {
        controlStickMagnitude = 90.0f;
    }
    controlStickMagnitude = controlStickMagnitude * 2.0f / 3.0f;

    play->isOverrideInputOn = true;
    Actor_SetControlStickData(play, &play->overrideInput, controlStickMagnitude, controlStickAngle);

    if (distXZ < 5.0f) {
        EnLiftNuts_SetupIdle(self, play);
    }
}
}
