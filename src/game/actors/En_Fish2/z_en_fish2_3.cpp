/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Fish2/z_en_fish2.c.
 * func_80B2A01C, in its own unit so the matched functions in the other marine-lab units are left alone.
 * `this` is `self`. IsNext takes 0 and Queue takes 1. The wait is 15 frames scaled by 3/2 and rounded. */
#include "game/actors/En_Fish2/z_en_fish2.h"

extern "C" {

void func_80B2A01C(EnFish2* self, PlayState* play) {
    if (self->unk_2B4 == 0) {
        if (!CutsceneManager_IsNext(self->csIdList[0], 0)) {
            CutsceneManager_Queue(self->csIdList[0], 1);
        } else {
            self->unk_2B4 = (s16)(15 * 3.0f / 2.0f + 0.5f);
            CutsceneManager_StartWithPlayerCs(self->csIdList[0], &self->actor);
            self->actionFunc = func_80B2A094;
        }
    }
}
}
