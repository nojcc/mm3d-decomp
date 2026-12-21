/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Al/z_en_al.c.
 * FUN_0028f8dc (0x28F8DC) is mm's EnAl_ChangeAnim, unchanged; its shape is shared, so the symbol is FUN_. It is
 * declared in src/game/actors/En_Ah/z_en_ah.h, as its matched caller FUN_00330798 (mm's EnAl func_80BDEFE4) sits in
 * En_Ah's directory. `this` is `self`. It copies skelAnime.playSpeed to animPlaySpeed with CopyF32.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "game/actors/En_Al/z_en_al.h"

extern "C" {

s32 FUN_0028f8dc(EnAl* self, s32 animIndex) {
    s32 changeAnim = false;
    s32 didAnimChange = false;

    if ((animIndex == ENAL_ANIM_1) || (animIndex == ENAL_ANIM_2)) {
        if ((self->animIndex != ENAL_ANIM_1) && (self->animIndex != ENAL_ANIM_2)) {
            changeAnim = true;
        }
    } else if (self->animIndex != animIndex) {
        changeAnim = true;
    }

    if (changeAnim) {
        self->animIndex = animIndex;
        didAnimChange = SubS_ChangeAnimationByInfoS(&self->skelAnime, sEnAlAnimationInfo, animIndex);
        CopyF32(&self->animPlaySpeed, &self->skelAnime.playSpeed);
    }

    return didAnimChange;
}
}
