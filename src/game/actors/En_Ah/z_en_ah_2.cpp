/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Ah/z_en_ah.c.
 * Its own unit: EnAh_GetMsgScript is static in z_en_ah.cpp and inlined into the matched func_80BD3768.
 * MM3D's: the on-frame test is FUN_0022dc60 with 2.0f / 3, and the animation indices are 6 and 5
 * (mm's ENAH_ANIM_2 and ENAH_ANIM_3). `this` is `self`. */
#include "game/actors/En_Ah/z_en_ah.h"

extern "C" {

void FUN_00330798(EnAh* self, PlayState* play) {
    if (self->unk_2FE == 0) {
        FUN_0028f8dc(self, 6);
        self->unk_2FE++;
    } else if ((self->unk_2FE == 1) && FUN_0022dc60(&self->skelAnime, self->skelAnime.endFrame, 2.0f / 3)) {
        FUN_0028f8dc(self, 5);
        self->unk_2FE++;
    }
}
}
