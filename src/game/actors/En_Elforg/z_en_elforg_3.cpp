/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Elforg/z_en_elforg.c.
 * EnElforg_MoveToTarget is NON_MATCHING: see the comment on it. `this` is `self`. */
#include "game/actors/En_Elforg/z_en_elforg.h"

extern "C" {

#ifdef NON_MATCHING
// MM3D's: 30 frames a second (0x1555 for mm's 0x2000 at 0x386D1C, 29/30 for 0.9), and it turns by 0x800 or 0x200 when
// the target is nearer than 100 (0x386CC4 to 0x386D14). About 41 words off: the game saves two registers more
// (0x386BF8).
static void EnElforg_ApproachTargetYPosition(EnElforg* self, Vec3f* targetPos) {
    f32 yDifference = targetPos->y - self->actor.world.pos.y;

    if (fabsf(yDifference) < self->actor.speed) {
        self->actor.world.pos.y = targetPos->y;
    } else if (yDifference > 0.0f) {
        self->actor.world.pos.y += self->actor.speed * (2.0f / 3.0f);
    } else {
        self->actor.world.pos.y -= self->actor.speed * (2.0f / 3.0f);
    }
}

static void EnElforg_ApproachTargetSpeedXZ(EnElforg* self) {
    if (self->actor.speed > self->targetSpeedXZ) {
        self->actor.speed *= 29.0f / 30.0f;
    } else if (self->actor.speed < (self->targetSpeedXZ - 0.1f)) {
        self->actor.speed += 2.0f / 30.0f;
    } else {
        self->actor.speed = self->targetSpeedXZ;
    }
}

void EnElforg_MoveToTarget(EnElforg* self, Vec3f* targetPos) {
    s16 targetAngle;

    self->actor.shape.yOffset +=
        100.0f *
        Math_SinS(
            ((self->timer > 0) ? (s32)(self->timer * 2.0f / 3.0f + 0.5f) : (s32)(self->timer * 2.0f / 3.0f - 0.5f))
            << 9);
    EnElforg_ApproachTargetYPosition(self, targetPos);
    targetAngle = Math_Atan2S_XY(-(self->actor.world.pos.z - targetPos->z), -(self->actor.world.pos.x - targetPos->x));

    if (self->targetSpeedXZ > 2.0f) {
        if (self->actor.xzDistToPlayer < 100.0f) {
            Math_SmoothStepToS(&self->actor.world.rot.y, targetAngle, 2, 0x800, 0x200);
        } else {
            Math_SmoothStepToS(&self->actor.world.rot.y, targetAngle, 2, 0x400, 0x100);
        }
    } else {
        targetAngle += 0x1555;
        Math_SmoothStepToS(&self->actor.world.rot.y, targetAngle, 10, 0x200, 0x80);
    }

    EnElforg_ApproachTargetSpeedXZ(self);
    Actor_MoveWithGravity(&self->actor);
}
#endif
}
