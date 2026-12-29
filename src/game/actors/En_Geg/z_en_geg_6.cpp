/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Geg/z_en_geg.c.
 * func_80BB27D4. `this` is `self`. MM3D's: the message is closed by FUN_001d17fc (0x547644), where mm sets msgMode and
 * stateTimer. */
#include "game/actors/En_Geg/z_en_geg.h"

extern "C" {

#ifdef NON_MATCHING
// 9 words off: the registers of the text id and of the value it is compared with (0x5475D8).
void func_80BB27D4(EnGeg* self, PlayState* play) {
    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        switch (self->unk_496) {
            case 0xD63:
                FUN_001d17fc(MessageMgr_Get()->window, 1);
                self->actionFunc = FUN_0052d584;
                break;

            case 0xD69:
                self->nextCsId = self->csIdList[6];
                FUN_001d17fc(MessageMgr_Get()->window, 1);
                self->actionFunc = FUN_005473d8;
                break;

            case 0xD6D:
            case 0xD6F:
            case 0xD8A:
                FUN_001d17fc(MessageMgr_Get()->window, 1);
                self->actionFunc = FUN_00299a50;
                break;

            case 0xD72:
            case 0xD75:
            case 0xD8B:
                FUN_001d17fc(MessageMgr_Get()->window, 1);
                self->unk_D00 &= ~0x10;
                self->nextCsId = self->csIdList[7];
                self->actionFunc = FUN_005473d8;
                break;

            default:
                self->unk_496 = func_80BB16D0(self);
                Message_StartTextbox(play, self->unk_496, &self->actor);
                break;
        }
    }
}
#endif
}
