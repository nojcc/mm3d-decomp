/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Jc_Mato/z_en_jc_mato.c.
 * EnJcMato_Idle, in its own unit so the statics in z_en_jc_mato.cpp stay inlined. `this` is `self`. */
#include "game/actors/En_Jc_Mato/z_en_jc_mato.h"

extern "C" {

void EnJcMato_Idle(EnJcMato* self, PlayState* play) {
    if (self->hitFlag) {
        if (DECR(self->despawnTimer) == 0) {
            Actor_Kill(&self->actor);
        }
    }
}
}
