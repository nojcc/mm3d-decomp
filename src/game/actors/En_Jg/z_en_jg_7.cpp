/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Jg/z_en_jg.c.
 * FUN_00322794 (mm's EnJg_TeachLullabyIntro), in its own unit so the matched functions in the other guru
 * units are left alone. Named FUN_: three game copies share this code and nothing names it.
 * `this` is `self`. IsNext takes 0 and Queue takes 1. */
#include "game/actors/En_Jg/z_en_jg.h"

extern "C" {

void FUN_00322794(EnJg* self, PlayState* play) {
    if (CutsceneManager_IsNext(self->csId, 0)) {
        CutsceneManager_Start(self->csId, &self->actor);
        self->actionFunc = EnJg_LullabyIntroCutsceneAction;
    } else {
        if (CutsceneManager_GetCurrentCsId() == CS_ID_GLOBAL_TALK) {
            CutsceneManager_Stop(CS_ID_GLOBAL_TALK);
        }
        CutsceneManager_Queue(self->csId, 1);
    }
}
}
