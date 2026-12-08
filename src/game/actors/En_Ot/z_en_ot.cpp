/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Ot/z_en_ot.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's:
 * func_80B5CE6C is static: MM3D inlines it into func_80B5CB0C. */
#include "game/actors/En_Ot/z_en_ot.h"

extern "C" {

static void func_80B5CE6C(EnOt* self, PlayState* play) {
    self->unk_384 = 0;
    self->unk_32C |= 0x20;
    SubS_ChangeAnimationBySpeedInfo(&self->skelAnime, sEnOtAnimationSpeedInfo, SEAHORSE_ANIM_0, &self->animIndex);
    self->actionFunc = func_80B5CEC8;
}

void func_80B5CB0C(EnOt* self, PlayState* play) {
    Math_SmoothStepToF(&self->actor.scale.x, 1.3f * 0.01f, 0.7f, 0.0001f, 0.01f);
    Actor_SetScale(&self->actor, self->actor.scale.x);
    if (self->actor.scale.x == 1.3f * 0.01f) {
        self->unk_32C |= 0x800;
        func_80B5CE6C(self, play);
    }
}
}
