/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Obj_Hakaisi/z_obj_hakaisi.c.
 * func_80B149C0, in its own unit so the matched functions in z_obj_hakaisi.cpp stay as they are.
 * `this` is `self`. The wait is 60 frames scaled to 30fps, and IsNext takes 0. */
#include "game/actors/Obj_Hakaisi/z_obj_hakaisi.h"

extern "C" {

void func_80B149C0(ObjHakaisi* self, PlayState* play) {
    if (self->unk_19A < 60 * 3 / 2) {
        self->unk_19A++;
    } else if ((self->csId != CS_ID_NONE) && !CutsceneManager_IsNext(self->csId, 0)) {
        CutsceneManager_Stop(self->csId);
    }
}
}
