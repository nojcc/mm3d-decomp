/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bombers2/z_en_bombers2.c.
 * EnBombers2_ChangeAnim. Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d.
 * MM3D's animations are indices: the last frame is FUN_00240c08 and the change is FUN_0046bf8c. */
#include "game/actors/En_Bombers2/z_en_bombers2.h"

extern "C" {

void EnBombers2_ChangeAnim(EnBombers2* self, s32 animIndex, f32 playSpeed) {
    f32 endFrame;

    self->animIndex = animIndex;
    endFrame = FUN_00240c08(&self->skelAnime, (struct AnimationHeader*)sEnBombers2Anims[self->animIndex]);
    self->lastAnimFrame = endFrame;
    FUN_0046bf8c(&self->skelAnime, (struct AnimationHeader*)sEnBombers2Anims[self->animIndex], playSpeed, 0.0f,
                 endFrame, sEnBombers2AnimModes[self->animIndex], -10.0f);
}
}
