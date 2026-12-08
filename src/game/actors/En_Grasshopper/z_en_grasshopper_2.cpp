/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Grasshopper/z_en_grasshopper.c:
 * EnGrasshopper_ChangeAnim, which the game calls out of line from z_en_grasshopper.cpp's functions, where armcc
 * would inline it in one unit. Body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's:
 * mm's sAnimations is sEnGrasshopperAnimations, data at 0x0067844C holding animation indices, and sAnimationModes
 * is sEnGrasshopperAnimationModes (0x00678470); Animation_GetLastFrame takes the skeleton (FUN_00240c08), and
 * Animation_Change is FUN_0046bf8c. */
#include "game/actors/En_Grasshopper/z_en_grasshopper.h"

extern "C" {

void EnGrasshopper_ChangeAnim(EnGrasshopper* self, s32 animIndex) {
    f32 morphFrames;

    self->animEndFrame = FUN_00240c08(&self->skelAnime, sEnGrasshopperAnimations[animIndex]);
    morphFrames = 0.0f;
    if ((animIndex == DRAGONFLY_ANIM_ATTACK) || (animIndex == DRAGONFLY_ANIM_HOVER) ||
        (animIndex == DRAGONFLY_ANIM_DAMAGE)) {
        morphFrames = -3.0f;
    }

    FUN_0046bf8c(&self->skelAnime, sEnGrasshopperAnimations[animIndex], 1.0f, 0.0f, self->animEndFrame,
                 sEnGrasshopperAnimationModes[animIndex], morphFrames);
}
}
