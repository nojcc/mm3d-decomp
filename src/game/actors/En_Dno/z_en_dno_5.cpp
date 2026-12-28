/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Dno/z_en_dno.c.
 * func_80A725E0, in its own unit: func_80A72598 (z_en_dno_2.cpp) calls it out of line. `this` is `self`.
 * FUN_002c9418 is mm's func_80A725F8. */
#include "game/actors/En_Dno/z_en_dno.h"

extern "C" {

void func_80A725E0(EnDno* self, PlayState* play) {
    self->actionFunc = FUN_002c9418;
}
}
