/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Gm/z_en_gm.c.
 * EnGm_ChangeAnim only so far. MM3D's: the object slot test is objectSlot >= 0 (mm's > OBJECT_SLOT_NONE).
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "game/actors/En_Gm/z_en_gm.h"

extern "C" {

s32 EnGm_ChangeAnim(EnGm* self, PlayState* play, s32 animIndex) {
    s8 objectSlot = self->objectSlot;
    s32 changeAnim = false;
    s32 didAnimChange = false;

    if ((animIndex == 0) || (animIndex == 1)) {
        if ((self->animIndex != 0) && (self->animIndex != 1)) {
            changeAnim = true;
        }
    } else if (self->animIndex != animIndex) {
        changeAnim = true;
    }

    if (changeAnim) {
        if (objectSlot >= 0) {
            self->animIndex = animIndex;
            didAnimChange = SubS_ChangeAnimationByInfoS(&self->skelAnime, sEnGmAnimationInfo, animIndex);
            CopyF32(&self->animPlaySpeed, &self->skelAnime.unk_3C.playSpeed);
        }
    }

    return didAnimChange;
}
}
