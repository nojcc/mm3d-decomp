/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_An/z_en_an.c.
 * EnAn_ChangeAnim (0x28FA18). `this` is `self`. MM3D's has no object slots: mm picks Anju's second, third or fourth
 * object by animIndex, returns false when it is not loaded, and switches gSegments[6] around the change; MM3D does
 * none of this and its play parameter is unused. It copies skelAnime.unk_3C.playSpeed to animPlaySpeed with CopyF32.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "game/actors/En_An/z_en_an.h"

extern "C" {

s32 EnAn_ChangeAnim(EnAn* self, PlayState* play, s32 animIndex) {
    s32 changeAnim = false;
    s32 didAnimChange = false;

    switch (animIndex) {
        case ENAN_ANIM_IDLE:
        case ENAN_ANIM_IDLE_MORPH:
            if ((self->animIndex != ENAN_ANIM_IDLE) && (self->animIndex != ENAN_ANIM_IDLE_MORPH)) {
                changeAnim = true;
            }
            break;

        case ENAN_ANIM_WALK:
        case ENAN_ANIM_WALK2:
            if ((self->animIndex != ENAN_ANIM_WALK) && (self->animIndex != ENAN_ANIM_WALK2)) {
                changeAnim = true;
            }
            break;

        case ENAN_ANIM_SIT:
        case ENAN_ANIM_SIT_MORPH:
            if ((self->animIndex != ENAN_ANIM_SIT) && (self->animIndex != ENAN_ANIM_SIT_MORPH)) {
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
        didAnimChange = SubS_ChangeAnimationByInfoS(&self->skelAnime, sEnAnAnimationInfo, animIndex);
        CopyF32(&self->animPlaySpeed, &self->skelAnime.unk_3C.playSpeed);
    }

    return didAnimChange;
}
}
