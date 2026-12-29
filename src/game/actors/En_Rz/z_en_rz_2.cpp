/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Rz/z_en_rz.c.
 * func_80BFC214, in its own unit: the game calls func_80BFBE70 out of line, and armcc inlines it into a caller
 * in z_en_rz.cpp. `this` is `self`. MM3D queues the actor's cutscene again while func_80BFBE70 runs one, and its
 * skeleton update and func_80BFBFAC are inlined as in z_en_rz.cpp. */
#include "game/actors/En_Rz/z_en_rz.h"

extern "C" {

void func_80BFC214(EnRz* self, PlayState* play) {
    EnRz_UpdateSkelAnime(self, play);
    if (!func_80BFBE70(self, play)) {
        if (func_80BFBFAC(self, play)) {
            self->actionFunc = func_80BFC19C;
        }
    } else if (self->actor.csId != CS_ID_NONE) {
        CutsceneManager_Queue(self->actor.csId, 1);
    }
}
}
