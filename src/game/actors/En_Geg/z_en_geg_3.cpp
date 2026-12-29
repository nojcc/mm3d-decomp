/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Geg/z_en_geg.c.
 * FUN_00269540 (0x269540) is mm's func_80BB2A54 but for `this`, which is `self` in C++ as in zeldaret/oot3d. Its timer
 * is 98 where mm's is 65 (0x2695B0), and the message closes through FUN_001d17fc (0x2695C4 to 0x2695D0) where mm sets
 * msgMode and stateTimer. FUN_005476dc is mm's func_80BB347C, and FUN_003da920 its func_80BB16D0. */
#include "game/actors/En_Geg/z_en_geg.h"

extern "C" {

void FUN_00269540(EnGeg* self, PlayState* play) {
    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        if (self->unk_496 == 0xD65) {
            CutsceneManager_Stop(self->csId);
            self->unk_D00 &= ~0x10;
            self->unk_244 = 98;
            FUN_001d17fc(MessageMgr_Get()->window, 1);
            self->actionFunc = FUN_005476dc;
        } else {
            self->unk_496 = FUN_003da920(self);
            Message_StartTextbox(play, self->unk_496, &self->actor);
        }
    }
}
}
