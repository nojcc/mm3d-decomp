/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Famos/z_en_famos.c. Function bodies unchanged but for `this`, which is `self` in C++ as in
 * zeldaret/oot3d. */
#include "game/actors/En_Famos/z_en_famos.h"

extern "C" {

void EnFamos_DeathFade(EnFamos* self, PlayState* play) {
    Actor* enBom;

    if (self->debrisTimer == 0) {
        enBom = self->actor.child;
        if (enBom != NULL) {
            enBom->parent = NULL;
        }
        Actor_Kill(&self->actor);
    }
}
}
