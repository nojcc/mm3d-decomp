/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Syateki_Dekunuts/z_en_syateki_dekunuts.c.
 * The out-of-line EnSyatekiDekunuts_SetupWaitToEmerge that EnSyatekiDekunuts_Burrow calls, as mm's. `this` is
 * `self`. */
#include "game/actors/En_Syateki_Dekunuts/z_en_syateki_dekunuts.h"

extern "C" {

void EnSyatekiDekunuts_SetupWaitToEmerge(EnSyatekiDekunuts* self) {
    self->timer = 0;
    self->actionFunc = EnSyatekiDekunuts_WaitToEmerge;
}
}
