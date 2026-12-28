/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Kujiya/z_en_kujiya.c.
 * EnKujiya_SetupWait, in its own file so it stays out of line in EnKujiya_FinishGivePrize and EnKujiya_TurnToOpen,
 * which call it. `this` is `self`. The action it stores is FUN_0042c36c (mm's EnKujiya_Wait). */
#include "game/actors/En_Kujiya/z_en_kujiya.h"

extern "C" {

void EnKujiya_SetupWait(EnKujiya* self) {
    self->actionFunc = FUN_0042c36c;
}
}
