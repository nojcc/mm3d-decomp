/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Minideath/z_en_minideath.c.
 * EnMinideath_Intro3, in its own unit so the one-caller statics in the other units stay inlined.
 * `this` is `self`. The crowd setup is inlined, and it stores the speed before the rotation, as the other unit does. */
#include "game/actors/En_Minideath/z_en_minideath.h"

extern "C" {

static void EnMinideath_SetupCrowdParent(EnMinideath* self) {
    self->actor.speed = 0.0f;
    self->actor.shape.rot.x = 0;
    self->actionFunc = EnMinideath_CrowdParent;
}

void EnMinideath_Intro3(EnMinideath* self, PlayState* play) {
    Vec3f target;
    f32 dist;
    s16 yaw;
    s32 stepDone;

    stepDone =
        Math_ScaledStepToS(&self->actor.shape.rot.y, self->spawnShapeYaw + self->actor.parent->shape.rot.y, 0x800);
    Math_ScaledStepToS(&self->actor.shape.rot.x, 0, 0x800);
    yaw = self->spawnShapeYaw + self->actor.parent->shape.rot.y;
    target.x = self->actor.parent->world.pos.x + Math_SinS(yaw) * 60.0f;
    target.z = self->actor.parent->world.pos.z + Math_CosS(yaw) * 60.0f;
    target.y = self->actor.parent->world.pos.y + self->initialHeightDiffFromParent;
    dist = Math_Vec3f_StepTo(&self->actor.world.pos, &target, 10.0f);
    if (stepDone && (dist < 20.0f)) {
        EnMinideath_SetupCrowdParent(self);
    }
}
}
