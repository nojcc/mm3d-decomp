/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Aob_01/z_en_aob_01.c. Function bodies unchanged but for `this`, which is `self` in C++ as
 * in zeldaret/oot3d. */
#include "game/actors/En_Aob_01/z_en_aob_01.h"

extern "C" {

void EnAob01_Race_SkipNonRaceCutscene(EnAob01* self, PlayState* play) {
    CutsceneManager_Stop(self->csId);
    self->csId = CutsceneManager_GetAdditionalCsId(self->csId);
    self->actionFunc = EnAob01_Race_StartCutscene;
}
}
