/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Daiku2/z_en_daiku2.c.
 * EnDaiku2_ChangeAnim in its own unit: the other units call it out of line. The last frame is FUN_00240c08 and
 * the change is FUN_0046bf8c. */
#include "game/actors/En_Daiku2/z_en_daiku2.h"

extern "C" {

extern AnimationHeader* sEnDaiku2Animations[]; // 0x00672DF4
extern u8 sEnDaiku2AnimationModes[];           // 0x00672E20

void EnDaiku2_ChangeAnim(EnDaiku2* self, s32 animIndex) {
    f32 playSpeed = 1.0f;

    self->animIndex = animIndex;
    self->animEndFrame = FUN_00240c08(&self->skelAnime, sEnDaiku2Animations[self->animIndex]);
    if (self->animIndex == ENDAIKU2_ANIM_3) {
        playSpeed = 2.0f;
    }
    FUN_0046bf8c(&self->skelAnime, sEnDaiku2Animations[self->animIndex], playSpeed, 0.0f, self->animEndFrame,
                 sEnDaiku2AnimationModes[self->animIndex], -4.0f);
}
}
