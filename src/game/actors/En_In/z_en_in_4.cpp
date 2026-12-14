/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_In/z_en_in.c.
 * func_808F5A34, in its own unit so the matched functions in z_en_in.cpp stay as they are. `this` is `self`.
 * The day is gCommonData.save.day. */
#include "game/actors/En_In/z_en_in.h"

extern "C" {

void func_808F5A34(EnIn* self, PlayState* play) {
    if (gCommonData.save.day != 3) {
        func_808F5728(play, self, 3, &self->unkF54);
    } else {
        func_808F5728(play, self, 7, &self->unkF54);
    }
}
}
