/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Encount3/z_en_encount3.c.
 * func_809AD194, in its own unit so func_809AD084 stays as it is. `this` is `self`.
 * The switch test is >= 0 (SWITCH_FLAG_NONE is -1). MM3D also clears unk_290. */
#include "game/actors/En_Encount3/z_en_encount3.h"

extern "C" {

void func_809AD194(EnEncount3* self, PlayState* play) {
    if (self->unk14E == 0) {
        self->unk178 = 0.0f;
        if (self->switchFlag >= 0) {
            Flags_SetSwitch(play, self->switchFlag);
        }
        self->actionFunc = func_809AD1EC;
        self->unk_290 = 0;
    }
}
}
