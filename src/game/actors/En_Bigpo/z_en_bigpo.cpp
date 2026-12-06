/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bigpo/z_en_bigpo.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d. */
#include "game/actors/En_Bigpo/z_en_bigpo.h"

extern "C" {

void EnBigpo_ScoopSoulFadingAway(EnBigpo* self, PlayState* play) {
    EnBigpo_AdjustPoAlpha(self, -13);
    if (self->mainColor.a == 0) { // fully invisible
        Actor_Kill(&self->actor);
    }
}
}
