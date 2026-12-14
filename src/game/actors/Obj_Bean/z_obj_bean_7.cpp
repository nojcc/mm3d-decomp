/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Bean/z_obj_bean.c.
 * func_80938C1C, in its own unit so the statics of the other bean units stay inlined.
 * `this` is `self`. The chest sound is NA_SE_SY_TRE_BOX_APPEAR. */
#include "game/actors/Obj_Bean/z_obj_bean.h"

extern "C" {

void func_80938C1C(Actor* thisx, PlayState* play) {
    ObjBean* self = (ObjBean*)thisx;

    if (self->unk_1B2 > 0) {
        self->unk_1B2--;
    }

    if (self->unk_1DF > 0) {
        self->unk_1DF--;
        if (self->unk_1DF == 0) {
            Audio_PlaySfx(NA_SE_SY_TRE_BOX_APPEAR);
        }
    }

    self->actionFunc(self, play);
}
}
