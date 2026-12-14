/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Jg/z_en_jg.c.
 * EnJg_SetupWalk, in its own unit so the matched functions in the other units stay as they are.
 * `this` is `self`. The freeze timer is 1500, mm's 1000 scaled by 3/2. */
#include "game/actors/En_Jg/z_en_jg.h"

extern "C" {

void EnJg_SetupWalk(EnJg* self, PlayState* play) {
    if (self->animIndex != EN_JG_ANIM_WALK) {
        self->animIndex = EN_JG_ANIM_WALK;
        self->freezeTimer = 1500;
        SubS_ChangeAnimationByInfoS(&self->skelAnime, sEnJgAnimationInfo, self->animIndex);
        self->actionFunc = EnJg_Walk;
    } else {
        self->freezeTimer = 1500;
        self->actionFunc = EnJg_Walk;
    }
}
}
