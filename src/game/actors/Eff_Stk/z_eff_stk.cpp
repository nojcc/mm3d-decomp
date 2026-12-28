/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Eff_Stk/z_eff_stk.c.
 * FUN_003c8350 is mm's EffStk_Update, in the update slot of the profile at 0x66E34C (named FUN_: other functions
 * share its code shape). `this` is `self`. */
#include "game/actors/Eff_Stk/z_eff_stk.h"

extern "C" {

void FUN_003c8350(Actor* thisx, PlayState* play) {
    EffStk* self = (EffStk*)thisx;

    self->actionFunc(self, play);
}
}
