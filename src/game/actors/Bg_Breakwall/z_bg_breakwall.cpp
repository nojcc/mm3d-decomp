/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Breakwall/z_bg_breakwall.c.
 * func_808B78DC (0x3BF7A0), by its place in the table at 0x65C534 (+0x10 of entry 7). `this` is `self`.
 * MM3D's only sets the scale: mm's
 * Actor_PlaySfx_Flagged(NA_SE_EV_TORNADE - SFX_FLAG) is not there. */
#include "game/actors/Bg_Breakwall/z_bg_breakwall.h"

extern "C" {

void func_808B78DC(BgBreakwall* self, PlayState* play) {
    Actor_SetScale(&self->dyna.actor, 3.5f);
}
}
