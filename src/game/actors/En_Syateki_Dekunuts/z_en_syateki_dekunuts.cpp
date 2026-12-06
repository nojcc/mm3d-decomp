/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Syateki_Dekunuts/z_en_syateki_dekunuts.c. Function body as mm's but for `this`, which is
 * `self` in C++ as in zeldaret/oot3d, and MM3D's wait of 30 where mm's is 20. */
#include "game/actors/En_Syateki_Dekunuts/z_en_syateki_dekunuts.h"

extern "C" {

void EnSyatekiDekunuts_GameEnd(EnSyatekiDekunuts* self, PlayState* play) {
    if (self->waitTimer > 30) {
        EnSyatekiDekunuts_SetupWaitForSignal(self);
        self->waitTimer = 0;
    } else {
        self->waitTimer++;
    }
}
}
