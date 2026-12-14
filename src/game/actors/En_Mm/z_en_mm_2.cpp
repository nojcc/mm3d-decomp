/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Mm/z_en_mm.c.
 * func_80965D3C, in its own unit so the static and the NON_MATCHING init in z_en_mm.cpp stay as they are.
 * `this` is `self`. IsNext takes 0 and Queue takes 1. EnMm_SetupAction is inlined. */
#include "game/actors/En_Mm/z_en_mm.h"

extern "C" {

static void EnMm_SetupAction(EnMm* self, EnMmActionFunc actionFunc) {
    self->actionFunc = actionFunc;
}

void func_80965D3C(EnMm* self, PlayState* play) {
    s16 csId = CutsceneManager_GetAdditionalCsId(self->actor.csId);

    if (CutsceneManager_IsNext(csId, 0)) {
        CutsceneManager_StartWithPlayerCs(csId, &self->actor);
        EnMm_SetupAction(self, func_80965DB4);
    } else {
        CutsceneManager_Queue(csId, 1);
    }
}
}
