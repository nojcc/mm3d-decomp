/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Elf/z_en_elf.c.
 * func_8088D7F8, unchanged, with `this` renamed `self`; func_8088D5A0 is static, and MM3D inlines it. The two calls
 * (0x3437B4, 0x3849F8) pass the player's waist, as two of mm's three do. */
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
}
