/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Nnh/z_en_nnh.c: EnNnh_SetupWaitForDialogue, in its own unit: EnNnh_Dialogue
 * (z_en_nnh.cpp) calls it out of line. `this` is `self`. */
#include "game/actors/En_Nnh/z_en_nnh.h"

extern "C" {

void EnNnh_SetupWaitForDialogue(EnNnh* self) {
    self->actionFunc = EnNnh_WaitForDialogue;
}
}
