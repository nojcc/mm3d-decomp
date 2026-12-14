/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Death/z_en_death.c.
 * EnDeath_Dead, in its own unit so the matched functions in z_en_death.cpp stay as they are.
 * `this` is `self`. The timer steps down by 3 (mm's 5). */
#include "game/actors/En_Death/z_en_death.h"

extern "C" {

void EnDeath_Dead(EnDeath* self, PlayState* play) {
    if (self->actionTimer > 0) {
        self->actionTimer -= 3;
        if (self->actionTimer <= 0) {
            self->actionTimer = 0;
            Actor_Kill(&self->actor);
        }
    }
}
}
