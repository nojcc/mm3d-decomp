/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Death/z_en_death.c.
 * EnDeath_Dead, in its own unit so the matched functions in z_en_death.cpp stay as they are.
 * `this` is `self`. The timer steps down by 3 (mm's 5). EnDeath_UpdateCoreVelocityAndRotation is here too, since
 * z_en_death.cpp calls it; its rotation step is scaled for 30 frames a second (STEP_30FPS) before the truncation. */
#include "game/actors/En_Death/z_en_death.h"

#define STEP_30FPS(x) (((x) > 0) ? (s32)((x) * 2.0f / 3.0f + 0.5f) : (s32)((x) * 2.0f / 3.0f - 0.5f))

extern "C" {

void EnDeath_Dead(EnDeath* self, PlayState* play) {
    if (self->actionTimer > 0) {
        self->actionTimer -= 3;
        if (self->actionTimer <= 0) {
            self->actionTimer = 0;
            Actor_Kill(&self->actor);
        }
    }
}

void EnDeath_UpdateCoreVelocityAndRotation(EnDeath* self) {
    f32 tmp;

    self->coreVelocity = self->actor.world.pos.y - self->actor.home.pos.y;
    self->coreVelocity = CLAMP_MIN(self->coreVelocity, 0.0f);
    self->coreVelocity *= 0.02f;
    self->coreVelocity = SQ(self->coreVelocity) * 3.0f + 80.0f;

    tmp = 22.5f / (self->coreVelocity * (2 * M_PIf));
    self->coreRotation += (s16)STEP_30FPS(0x10000 * tmp);
}
}
