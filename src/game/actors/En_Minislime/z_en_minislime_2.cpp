/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Minislime/z_en_minislime.c: EnMinislime_MoveToGekko, which calls EnMinislime_SetupFall
 * out of line where z_en_minislime.cpp's EnMinislime_Disappear inlines it. Body as mm's but for `this`, which is
 * `self` in C++ as in zeldaret/oot3d, and MM3D's: EnMinislime_SetupGekkoThrow is static (MM3D inlines it), stores
 * velocity.y before speed and gravity, and its throwTimer is 15 (mm 10). */
#include "game/actors/En_Minislime/z_en_minislime.h"

extern "C" {

#ifdef NON_MATCHING
// EnMinislime_MoveToGekko, with EnMinislime_SetupGekkoThrow inlined: 10 words off, VFP register numbers only (the game
// holds 200.0f in s2 and 0.01f in s5, armcc s1 and s3).
static void EnMinislime_SetupGekkoThrow(EnMinislime* self) {
    f32 xzDistToPlayer;

    self->collider.base.acFlags |= AC_ON;
    self->collider.base.ocFlags1 |= OC1_ON;
    xzDistToPlayer = CLAMP_MIN(self->actor.xzDistToPlayer, 200.0f);
    self->actor.world.rot.y = self->actor.yawTowardsPlayer;
    self->actor.velocity.y = ((xzDistToPlayer - 200.0f) * 0.01f) + 3.0f;
    self->actor.speed = 17.5f;
    self->actor.gravity = -1.0f;
    self->actor.bgCheckFlags &= ~BGCHECKFLAG_GROUND;
    self->throwTimer = 15;
    self->actionFunc = EnMinislime_GekkoThrow;
}

void EnMinislime_MoveToGekko(EnMinislime* self, PlayState* play) {
    Math_StepToF(&self->actor.world.pos.x, self->actor.parent->world.pos.x, 10.0f);
    Math_StepToF(&self->actor.world.pos.z, self->actor.parent->world.pos.z, 10.0f);
    Math_StepToF(&self->actor.world.pos.y, self->actor.parent->world.pos.y + 80.0f, 10.0f);
    Math_StepToF(&self->actor.scale.x, 0.15f, 0.0075000003f);
    Math_StepToF(&self->actor.scale.y, 0.075f, 0.0037500001f);
    Math_StepToF(&self->actor.scale.z, 0.15f, 0.0075000003f);
    if (self->actor.params == MINISLIME_GEKKO_THROW) {
        EnMinislime_SetupGekkoThrow(self);
    } else if (self->actor.params == MINISLIME_IDLE) {
        EnMinislime_SetupFall(self, play);
    }
}
#endif
}
