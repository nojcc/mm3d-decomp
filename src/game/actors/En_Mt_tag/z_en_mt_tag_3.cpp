/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Mt_tag/z_en_mt_tag.c.
 * EnMttag_WaitForIntroCutscene, in its own unit so the matched functions in z_en_mt_tag.cpp stay as they are.
 * The list calls this the graveyard curtain's func_80B6DD00; it is the function after
 * EnMttag_WaitForIntroCutsceneToEnd and stores that action. IsNext takes 0 and Queue takes 1. */
#include "game/actors/En_Mt_tag/z_en_mt_tag.h"

extern "C" {

void FUN_002b9aa0(EnMttag* self, PlayState* play) {
    if (CutsceneManager_IsNext(self->actor.csId, 0)) {
        CutsceneManager_StartWithPlayerCs(self->actor.csId, &self->actor);
        self->actionFunc = EnMttag_WaitForIntroCutsceneToEnd;
        return;
    }
    CutsceneManager_Queue(self->actor.csId, 1);
}
}
