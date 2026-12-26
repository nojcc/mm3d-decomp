/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Al/z_en_al.c.
 * FUN_00330798 (0x330798) is mm's func_80BDEFE4; its shape is shared, so the symbol is FUN_. MM3D's: the on-frame test
 * is FUN_0022dc60 with 2.0f / 3. `this` is `self`. */
#include "game/actors/En_Al/z_en_al.h"

extern "C" {

void FUN_00330798(EnAl* self, PlayState* play) {
    if (self->unk_4E4 == 0) {
        FUN_0028f8dc(self, ENAL_ANIM_6);
        self->unk_4E4++;
    } else if ((self->unk_4E4 == 1) && FUN_0022dc60(&self->skelAnime, self->skelAnime.unk_3C.endFrame, 2.0f / 3)) {
        FUN_0028f8dc(self, ENAL_ANIM_5);
        self->unk_4E4++;
    }
}
}
