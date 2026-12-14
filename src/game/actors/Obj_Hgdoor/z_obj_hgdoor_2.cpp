/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Obj_Hgdoor/z_obj_hgdoor.c.
 * ObjHgdoor_StopCs, in its own unit so the matched functions in z_obj_hgdoor.cpp stay as they are.
 * `this` is `self`. The wait is 120 frames, mm's 80. IsNext takes 0. */
#include "game/actors/Obj_Hgdoor/z_obj_hgdoor.h"

extern "C" {

void ObjHgdoor_StopCs(ObjHgdoor* self, PlayState* play) {
    if (self->timer++ > 120) {
        if (!CutsceneManager_IsNext(self->csId, 0)) {
            CutsceneManager_Stop(self->csId);
        }
    }
}
}
