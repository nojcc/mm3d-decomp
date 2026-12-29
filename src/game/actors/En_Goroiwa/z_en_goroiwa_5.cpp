/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Goroiwa/z_en_goroiwa.c.
 * func_8093F34C is NON_MATCHING: see the comment on it. `this` is `self`. */
#include "game/actors/En_Goroiwa/z_en_goroiwa.h"

extern "C" {

#ifdef NON_MATCHING
// About 37 words off: the order of the float loads, and the position is reached through one more register.
s32 func_8093F34C(EnGoroiwa* self) {
    Vec3s* temp_v0;
    f32 tempX;
    f32 tempZ;
    f32 x;
    f32 z;

    Math_StepToF(&self->actor.speed, D_80942DFC[self->unk_1E4], 0.3f);
    FUN_001fc0ec(&self->actor);
    temp_v0 = &self->pathPoints[self->unk_1D8];
    self->actor.velocity.y *= 0.97f;
    x = temp_v0->x;
    z = temp_v0->z;

    tempX = x - self->actor.world.pos.x;
    tempZ = z - self->actor.world.pos.z;

    if (SQ(self->actor.speed + 1.0f) < (SQ(tempX) + SQ(tempZ))) {
        self->actor.world.pos.x += self->actor.velocity.x;
        self->actor.world.pos.y += self->actor.velocity.y;
        self->actor.world.pos.z += self->actor.velocity.z;
        self->unk_1E5 &= ~0x40;
        return false;
    }

    self->actor.world.pos.x = x;
    self->actor.world.pos.y += self->actor.velocity.y;
    self->actor.world.pos.z = z;
    self->unk_1E5 |= 0x40;
    return true;
}
#endif
}
