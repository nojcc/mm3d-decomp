/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Elf/z_en_elf.c.
 * func_8088D7F8, unchanged, with `this` renamed `self`; func_8088D5A0 is static, and MM3D inlines it. The two calls
 * (0x3437B4, 0x3849F8) pass the player's waist, as two of mm's three do. func_8088D660, NON_MATCHING below, is mm's,
 * unchanged too. */
#include "game/actors/En_Elf/z_en_elf.h"

extern "C" {

static void func_8088D5A0(EnElf* self, Vec3f* arg1, f32 arg2) {
    f32 yVelTarget = ((arg1->y + self->unk_224.y) - self->actor.world.pos.y) * arg2;
    f32 yVelAbs = fabsf(yVelTarget);
    f32 yVelDirection = (yVelTarget >= 0.0f) ? 1.0f : -1.0f;

    yVelAbs = CLAMP(yVelAbs, 0.0f, 30.0f);
    Math_StepToF(&self->actor.velocity.y, yVelAbs * yVelDirection, 32.0f);
}

void func_8088D7F8(EnElf* self, Vec3f* targetPos) {
    func_8088D5A0(self, targetPos, 0.2f);
    self->actor.velocity.x = 0.0f;
    self->actor.velocity.z = 0.0f;
    Actor_UpdatePos(&self->actor);
    self->actor.world.pos.x = targetPos->x + self->unk_224.x;
    self->actor.world.pos.z = targetPos->z + self->unk_224.z;
}

#ifdef NON_MATCHING
// 47 words off: which float registers hold x and z and their absolute values (0x2F19AC to 0x2F1AA0), and the load of
// targetPos->y, which the game has two instructions earlier (0x2F1A54 to 0x2F1A5C).
void func_8088D660(EnElf* self, Vec3f* targetPos, f32 arg2) {
    f32 xVelTarget = ((targetPos->x + self->unk_224.x) - self->actor.world.pos.x) * arg2;
    f32 zVelTarget = ((targetPos->z + self->unk_224.z) - self->actor.world.pos.z) * arg2;
    f32 xVelDirection = (xVelTarget >= 0.0f) ? 1.0f : -1.0f;
    f32 zVelDirection = (zVelTarget >= 0.0f) ? 1.0f : -1.0f;

    xVelTarget = fabsf(xVelTarget);
    zVelTarget = fabsf(zVelTarget);

    xVelTarget = CLAMP(xVelTarget, 0.0f, 30.0f) * xVelDirection;
    zVelTarget = CLAMP(zVelTarget, 0.0f, 30.0f) * zVelDirection;

    func_8088D5A0(self, targetPos, arg2);
    Math_StepToF(&self->actor.velocity.x, xVelTarget, 1.5f);
    Math_StepToF(&self->actor.velocity.z, zVelTarget, 1.5f);
    Actor_UpdatePos(&self->actor);
}
#endif
}
