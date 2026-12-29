/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bal/z_en_bal.c.
 * FUN_003f628c (0x3F628C), which reads as mm's EnBal_SetupTalk: EnBal_ThankYou ends with it (0x3F6218). `this` is
 * `self`. */
#include "game/actors/En_Bal/z_en_bal.h"

extern "C" {

void FUN_003f628c(EnBal* self) {
    self->timer = 0;
    self->actionFunc = FUN_002da988;
}
}
