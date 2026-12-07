/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Minideath/z_en_minideath.c. Function bodies as mm's but for `this`, which is `self` in C++
 * as in zeldaret/oot3d, and EnMinideath_Scatter's heights, read in place where mm copies them to the locals y and
 * parentY (with the locals the two compares take their operands the other way round). */
#include "game/actors/En_Minideath/z_en_minideath.h"

extern "C" {

void EnMinideath_CrowdParent(EnMinideath* self, PlayState* play) {
    s16 yaw = self->spawnShapeYaw + self->actor.parent->shape.rot.y;

    self->actor.world.pos.x = self->actor.parent->world.pos.x + Math_SinS(yaw) * 60.0f;
    self->actor.world.pos.z = self->actor.parent->world.pos.z + Math_CosS(yaw) * 60.0f;
    self->actor.world.pos.y = self->actor.parent->world.pos.y + self->initialHeightDiffFromParent;
    self->actor.shape.rot.y = self->actor.parent->shape.rot.y;
}

void EnMinideath_Dead(EnMinideath* self, PlayState* play) {
    if (self->actor.parent->update == NULL) {
        Actor_Kill(&self->actor);
    } else {
        Actor_PlaySfx_Flagged(&self->actor, NA_SE_EN_COMMON_EXTINCT_LEV);
    }
}

static void EnMinideath_SetupReturn(EnMinideath* self) {
    self->actor.params = MINIDEATH_ACTION_CONTINUE;
    self->actionFunc = EnMinideath_Return;
}

void EnMinideath_Scatter(EnMinideath* self, PlayState* play) {
    Math_StepToF(&self->actor.speed, 6.0f, 0.5f);

    if (Math_ScaledStepToS(&self->actor.shape.rot.y, self->moveDirection.y, 0x480) &&
        (self->actor.bgCheckFlags & BGCHECKFLAG_WALL)) {
        // Fly away from walls
        self->moveDirection.y = ((s32)Rand_Next() >> 18) + self->actor.wallYaw;
    }

    if (Math_ScaledStepToS(&self->actor.shape.rot.x, self->moveDirection.x, 0x480)) {
        if (self->actor.world.pos.y < self->actor.parent->home.pos.y + 50.0f) {
            self->moveDirection.x = -0x800 - (Rand_Next() >> 20);
        } else if (self->actor.world.pos.y > self->actor.parent->home.pos.y + 200.0f) {
            self->moveDirection.x = 0x800 + (Rand_Next() >> 20);
        }
    }

    if (self->timer == 0) {
        EnMinideath_SetupReturn(self);
    } else {
        self->timer--;
    }
}
}
