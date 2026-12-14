/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Zl4/z_en_zl4.c.
 * FUN_00483410, mm's EnZl4_Update. Another zeldaret function shares the code shape, so the name is FUN_.
 * mm's `alpha += 0` is not in the game. The skeleton update is FUN_004cfab0. `this` is `self`. */
#include "game/actors/En_Zl4/z_en_zl4.h"

extern "C" {

void FUN_00483410(Actor* thisx, PlayState* play) {
    EnZl4* self = (EnZl4*)thisx;

    FUN_004cfab0(&self->skelAnime);
    self->actionFunc(self, play);
}
}
