/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Dm_Hina/z_dm_hina.c.
 * func_80A1F5AC, in its own unit so the function in z_dm_hina_2.cpp stays as it is.
 * `this` is `self`. The manual cutscene is Cutscene_StartManual. */
#include "game/actors/Dm_Hina/z_dm_hina.h"

extern "C" {

void func_80A1F5AC(DmHina* self, PlayState* play) {
    self->unk17C--;
    if (self->unk17C == 0) {
        self->isDrawn = true;
        Cutscene_StartManual(play, &play->csCtx);
        self->subCamId = Play_CreateSubCamera(play);
        Play_ChangeCameraStatus(play, CAM_ID_MAIN, CAM_STATUS_WAIT);
        Play_ChangeCameraStatus(play, self->subCamId, CAM_STATUS_ACTIVE);
        self->actionFunc = func_80A1F63C;
    }
}
}
