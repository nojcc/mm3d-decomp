/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Dai/z_en_dai.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d. EnDai_ChangeAnim's table is
 * mm's sAnimationInfo, game data (sEnDaiAnimationInfo). */
#include "game/actors/En_Dai/z_en_dai.h"

extern "C" {

s32 EnDai_ChangeAnim(EnDai* self, s32 animIndex) {
    s32 changeAnim = false;
    s32 didAnimChange = false;

    switch (animIndex) {
        case ENDAI_ANIM_0:
        case ENDAI_ANIM_1:
            if ((self->animIndex != ENDAI_ANIM_0) && (self->animIndex != ENDAI_ANIM_1)) {
                changeAnim = true;
            }
            break;

        case ENDAI_ANIM_5:
        case ENDAI_ANIM_6:
            if ((self->animIndex != ENDAI_ANIM_5) && (self->animIndex != ENDAI_ANIM_6)) {
                changeAnim = true;
            }
            break;

        default:
            if (self->animIndex != animIndex) {
                changeAnim = true;
            }
            break;
    }

    if (changeAnim) {
        self->animIndex = animIndex;
        didAnimChange = SubS_ChangeAnimationByInfoS(&self->skelAnime, sEnDaiAnimationInfo, animIndex);
    }

    return didAnimChange;
}
}
