/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Encount2/z_en_encount2.c.
 * EnEncount2_Die, in its own unit so the statics in z_en_encount2.cpp stay inlined. `this` is `self`.
 * The switch test is at least 0. */
#include "game/actors/En_Encount2/z_en_encount2.h"

extern "C" {

void EnEncount2_Die(EnEncount2* self, PlayState* play) {
    if (self->deathTimer == 0) {
        if (self->switchFlag >= 0) {
            Flags_SetSwitch(play, self->switchFlag);
        }
        Actor_Kill(&self->dyna.actor);
    }
}
}
