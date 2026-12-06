/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Dinofos/z_en_dinofos.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d. */
#include "game/actors/En_Dinofos/z_en_dinofos.h"

extern "C" {

void EnDinofos_EndBreatheFire(EnDinofos* self, PlayState* play) {
    if (SkelAnime_Update(&self->skelAnime)) {
        EnDinofos_ChooseAction(self, play);
    }
}
}
