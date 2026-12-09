/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Ot/z_en_ot.c.
 * The game's out-of-line func_80B5CE6C: z_en_ot.cpp's copy is static, since MM3D inlines it into func_80B5CB0C.
 * Its body is mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d.
 */
#include "game/actors/En_Ot/z_en_ot.h"

extern "C" {

void func_80B5CE6C(EnOt* self, PlayState* play) {
    self->unk_384 = 0;
    self->unk_32C |= 0x20;
    SubS_ChangeAnimationBySpeedInfo(&self->skelAnime, sEnOtAnimationSpeedInfo, SEAHORSE_ANIM_0, &self->animIndex);
    self->actionFunc = func_80B5CEC8;
}
}
