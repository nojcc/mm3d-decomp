/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Gk/z_en_gk.c.
 * func_80B509A8. `this` is `self`; Rand_Centered is FUN_001e8770. */
#include "game/actors/En_Gk/z_en_gk.h"

extern "C" {

Color_RGBA8 D_80B533A0 = { 255, 255, 255, 255 };
Color_RGBA8 D_80B533A4 = { 50, 150, 150, 0 };

void func_80B509A8(EnGk* self, PlayState* play) {
    Vec3f sp4C;
    s16 phi_s1 = 0;

    self->unk_300.x += 2.0f * FUN_001e8770();
    self->unk_300.y += Rand_ZeroOne();
    self->unk_300.z += 2.0f * FUN_001e8770();

    self->unk_30C.x += 2.0f * FUN_001e8770();
    self->unk_30C.y += Rand_ZeroOne();
    self->unk_30C.z += 2.0f * FUN_001e8770();

    if (self->animIndex == ENGK_ANIM_0) {
        sp4C.x = 0.0f;
        sp4C.z = 0.0f;
        sp4C.y = -1.2f;
        phi_s1 = 25;
    } else if ((self->animIndex == ENGK_ANIM_2) || (self->animIndex == ENGK_ANIM_9) ||
               (self->animIndex == ENGK_ANIM_10) || (self->animIndex == ENGK_ANIM_11)) {
        sp4C.x = 0.0f;
        sp4C.z = 0.0f;
        sp4C.y = -0.5f;
        phi_s1 = 10;
    }

    EffectSsDtBubble_SpawnCustomColor(play, &self->unk_2E8, &self->unk_300, &sp4C, &D_80B533A0, &D_80B533A4,
                                      Rand_S16Offset(15, 15), phi_s1, false);
    EffectSsDtBubble_SpawnCustomColor(play, &self->unk_2F4, &self->unk_30C, &sp4C, &D_80B533A0, &D_80B533A4,
                                      Rand_S16Offset(15, 15), phi_s1, false);
}
}
