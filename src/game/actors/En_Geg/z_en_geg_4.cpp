/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Geg/z_en_geg.c.
 * FUN_002695e4 is mm's func_80BB2944. MM3D's differences: the animation is 17 (mm's 19, 0x269618); the end is tested
 * with FUN_0022dc60 (0x2696A0); the message closes with FUN_001d17fc where mm sets msgMode and stateTimer (0x269678).
 */
#include "game/actors/En_Geg/z_en_geg.h"

extern "C" {

void FUN_002695e4(EnGeg* self, PlayState* play) {
    u8 talkState = Message_GetState(&play->msgCtx);
    s16 endFrame = FUN_00240c08(&self->skelAnime, sEnGegAnimationInfo[self->animIndex].animation);

    if (self->animIndex == 17) {
        if (FUN_0022dc60(&self->skelAnime, endFrame, 2.0f / 3.0f)) {
            self->animIndex = 6;
            EnGeg_ChangeAnim(self, play);
        }
    } else if ((talkState == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        if (self->unk_496 == 0xD67) {
            FUN_001d17fc(MessageMgr_Get()->window, 1);
            self->nextCsId = self->csIdList[4];
            self->actionFunc = FUN_005473d8;
        } else {
            self->unk_496 = func_80BB16D0(self);
            Message_ContinueTextbox(play, self->unk_496);
        }
    }
}
}
