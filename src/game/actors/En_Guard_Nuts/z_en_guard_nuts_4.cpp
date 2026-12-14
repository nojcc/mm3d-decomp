/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Guard_Nuts/z_en_guard_nuts.c.
 * EnGuardNuts_SetupWait in its own unit, so the call in z_en_guard_nuts.cpp stays a call. `this` is `self`. */
#include "game/actors/En_Guard_Nuts/z_en_guard_nuts.h"

extern "C" {

void EnGuardNuts_SetupWait(EnGuardNuts* self) {
    EnGuardNuts_ChangeAnim(self, GUARD_NUTS_ANIM_WAIT_HEAD_TILT);
    self->state = GUARD_NUTS_WAIT_STATE;
    self->actionFunc = EnGuardNuts_Wait;
}
}
