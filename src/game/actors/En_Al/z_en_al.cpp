/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Al/z_en_al.c.
 * FUN_0028f8dc (0x28F8DC) is mm's EnAl_ChangeAnim, unchanged; its shape is shared, so the symbol is FUN_.
 * `this` is `self`. It copies skelAnime.unk_3C.playSpeed to animPlaySpeed with CopyF32.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6).
 * FUN_002d993c (mm's EnAl_Destroy) frees the skeleton after the collider (0x2D9960). */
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
        CopyF32(&self->animPlaySpeed, &self->skelAnime.unk_3C.playSpeed);
    }

    return didAnimChange;
}

void FUN_002d993c(Actor* thisx, PlayState* play) {
    EnAl* self = (EnAl*)thisx;

    Collider_DestroyCylinder(play, &self->unk_310);
    FUN_001fd148(&self->skelAnime);
}
}
