/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Nwc/z_en_nwc.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d. */
#include "game/actors/En_Nwc/z_en_nwc.h"

extern "C" {

void EnNwc_ToggleState(EnNwc* self) {
    self->actor.speed = 0.0f;
    if (self->state != NWC_STATE_CHECK_BREMAN) {
        EnNwc_ChangeState(self, NWC_STATE_CHECK_BREMAN);
    } else {
        EnNwc_ChangeState(self, Rand_ZeroFloat(2.0f) + 1.0f);
    }
}
}
