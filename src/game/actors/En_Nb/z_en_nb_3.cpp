/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Nb/z_en_nb.c.
 * EnNb_ChangeAnim in its own unit: z_en_nb.cpp calls it, and defining it there would inline it.
 * animIndex is at 0x678 and animPlaySpeed at 0x654. The animation table is 0x67F348.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6).
 * `this` is `self`. */
#include "game/actors/En_Nb/z_en_nb.h"

extern "C" {

s32 EnNb_ChangeAnim(EnNb* self, s32 animIndex) {
    s32 changeAnim = false;
    s32 didAnimChange = false;

    if ((animIndex == EN_NB_ANIM_0) || (animIndex == EN_NB_ANIM_1)) {
        if ((self->animIndex != EN_NB_ANIM_0) && (self->animIndex != EN_NB_ANIM_1)) {
            changeAnim = true;
        }
    } else if (self->animIndex != animIndex) {
        changeAnim = true;
    }

    if (changeAnim) {
        self->animIndex = animIndex;
        didAnimChange = SubS_ChangeAnimationByInfoS(&self->skelAnime, sEnNbAnimationInfo, animIndex);
        CopyF32(&self->animPlaySpeed, &self->skelAnime.unk_3C.playSpeed);
    }

    return didAnimChange;
}
}
