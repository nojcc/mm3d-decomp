/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Suttari/z_en_suttari.c. func_80BAD230.
 * `this` is `self`.
 * MM3D's: CutsceneManager_IsNext takes 0 and CutsceneManager_Queue takes 1, and the chase music is
 * FUN_0015d050 of NA_BGM_CHASE with the async flag in the high byte. */
#include "game/actors/En_Suttari/z_en_suttari.h"

#define NA_BGM_CHASE_ASYNC 0x1000003

extern "C" {

void func_80BAD230(EnSuttari* self, PlayState* play) {
    if (CutsceneManager_IsNext(self->csIdList[1], 0)) {
        CutsceneManager_Start(self->csIdList[1], &self->actor);
        self->textId = 0x2A31;
        Message_StartTextbox(play, self->textId, &self->actor);
        self->flags1 |= 0x4000;
        FUN_0015d050(NA_BGM_CHASE_ASYNC);
        self->actionFunc = func_80BAD380;
    } else {
        CutsceneManager_Queue(self->csIdList[1], 1);
    }
}
}
