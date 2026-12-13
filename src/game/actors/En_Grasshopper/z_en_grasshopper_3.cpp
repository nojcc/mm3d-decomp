/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Grasshopper/z_en_grasshopper.c.
 * EnGrasshopper_Bounced, in its own unit so the one-caller statics in z_en_grasshopper.cpp stay inlined.
 * MM3D's: the fly sound is 0x1000508, the flag already folded in. The index is an s16 and the angular
 * velocity is a float, converted where the step wants an s16. The action is stored before the two zeros. */
#include "game/actors/En_Grasshopper/z_en_grasshopper.h"

extern "C" {

void EnGrasshopper_Bounced(EnGrasshopper* self, PlayState* play) {
    f32 targetSpeed;

    Actor_PlaySfx(&self->actor, NA_SE_EN_BATTA_FLY);
    targetSpeed = (self->index * 0.05f) + 7.0f;
    Math_ApproachF(&self->actor.speed, targetSpeed, 0.4f, 0.8f);
    Math_SmoothStepToS(&self->actor.world.rot.z, self->targetRot.z, 5, 0x3E8, 5);
    self->targetRot.z *= 0.8f;
    Math_SmoothStepToS(&self->actor.world.rot.y, self->targetRot.y, 5, self->angularVelocity, 5);
    if (self->timer == 0) {
        self->collider.elements[0].base.atElemFlags |= (ATELEM_ON | ATELEM_SFX_WOOD);
        self->action = DRAGONFLY_ACTION_ROAM_IN_CIRCLES;
        self->timer = 0;
        self->waitTimer = self->timer;
        self->actionFunc = EnGrasshopper_RoamInCircles;
    }
}
}
