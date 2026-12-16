/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Honotrap/z_en_honotrap.c. Function body as mm's but for `this`, which is `self` in C++
 * as in zeldaret/oot3d. EnHonotrap_SetupEyeIdle is out of line in MM3D (EnHonotrap_EyeClose calls it), so it is in
 * its own unit. */
#include "game/actors/En_Honotrap/z_en_honotrap.h"

extern "C" {

void EnHonotrap_SetupEyeIdle(EnHonotrap* self) {
    self->actionFunc = EnHonotrap_EyeIdle;
    self->eyeState = HONOTRAP_EYE_SHUT;
}
}
