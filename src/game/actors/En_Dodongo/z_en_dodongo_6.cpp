/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Dodongo/z_en_dodongo.c.
 * func_80877D90, in its own unit so the matched functions in the other units stay as they are.
 * `this` is `self`. The update is FUN_004cfab0. A finished animation calls func_808773C4, loops animation 0,
 * and sets the timer from FUN_001f7488(10, 20). */
#include "game/actors/En_Dodongo/z_en_dodongo.h"

extern "C" {

void func_80877D90(EnDodongo* self, PlayState* play) {
    if (FUN_004cfab0(&self->skelAnime)) {
        func_808773C4(self);
        FUN_00512ba4(&self->skelAnime, 0);
        self->timer = FUN_001f7488(10, 20);
    }
}
}
