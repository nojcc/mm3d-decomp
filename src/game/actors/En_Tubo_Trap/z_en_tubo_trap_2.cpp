/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Tubo_Trap/z_en_tubo_trap.c.
 * EnTuboTrap_Levitate in its own unit. The spin is 0xD05, mm's 0x1388 times 2/3. */
#include "game/actors/En_Tubo_Trap/z_en_tubo_trap.h"

extern "C" {

void EnTuboTrap_Levitate(EnTuboTrap* self, PlayState* play) {
    self->actor.shape.rot.y += 0xD05;
    Math_ApproachF(&self->actor.world.pos.y, self->targetHeight, 0.8f, 3.0f);
    if (fabsf(self->actor.world.pos.y - self->targetHeight) < 10.0f) {
        self->actor.speed = 10.0f;
        self->actor.world.rot.y = self->actor.yawTowardsPlayer;
        self->actionFunc = EnTuboTrap_FlyAtPlayer;
    }
}
}
