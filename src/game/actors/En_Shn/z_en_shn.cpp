/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Shn/z_en_shn.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d. EnShn_IsFacingPlayer is static
 * (MM3D inlines it); its Rand_S16Offset is MM3D's FUN_001f7488, which scales base and range to 30 frames a second. */
#include "game/actors/En_Shn/z_en_shn.h"

extern "C" {

static s32 EnShn_IsFacingPlayer(EnShn* self) {
    s16 phi_v1;
    f32 range;

    if (self->unk_2C8 == 0) {
        phi_v1 = 0;
    } else {
        self->unk_2C8--;
        phi_v1 = self->unk_2C8;
    }
    if (phi_v1 == 0) {
        self->unk_2EC ^= 1;
        self->unk_2C8 = FUN_001f7488(30, 30);
    }
    if (self->unk_2EC != 0) {
        range = 120.0f;
    } else {
        range = 80.0f;
    }
    return Actor_IsFacingAndNearPlayer(&self->actor, range, 0x238C);
}

void func_80AE69E8(EnShn* self, PlayState* play) {
    Math_ApproachS(&self->actor.shape.rot.y, self->actor.world.rot.y, 3, 0x2AA8);
    if (CHECK_WEEKEVENTREG(WEEKEVENTREG_23_08) && EnShn_IsFacingPlayer(self)) {
        self->unk_1D8 |= 8;
    } else {
        self->unk_1D8 &= ~0x8;
    }
}
}
