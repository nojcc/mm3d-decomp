/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Geg/z_en_geg.c.
 * func_80BB26EC. `this` is `self`. MM3D's: the message is closed by FUN_001d17fc (0x52D550), where mm sets msgMode and
 * stateTimer. */
#include "game/actors/En_Geg/z_en_geg.h"

extern "C" {

void func_80BB26EC(EnGeg* self, PlayState* play) {
    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        switch (self->unk_496) {
            case 0xD5E:
                self->nextCsId = self->csIdList[1];
                self->actionFunc = FUN_005473d8;
                break;

            case 0xD61:
                CutsceneManager_Stop(self->csId);
                FUN_001d17fc(MessageMgr_Get()->window, 1);
                self->unk_D00 &= ~0x10;
                self->actionFunc = FUN_0052d584;
                return;

            default:
                break;
        }

        self->unk_496 = func_80BB16D0(self);
        Message_StartTextbox(play, self->unk_496, &self->actor);
    }
}
}
