/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Akindonuts/z_en_akindonuts.c:
 * func_80BEF20C. Its own file so the statics in z_en_akindonuts.cpp stay inlined.
 * MM3D's: the animation changes go through FUN_00315444, the last frame is FUN_00240c08's s32 tested with
 * FUN_0022dc60 at 2/3, and closing the text is FUN_001d17fc(MessageMgr_Get()->window, 1).
 */
#include "game/actors/En_Akindonuts/z_en_akindonuts.h"

extern "C" {

#ifdef NON_MATCHING
// 9 off. play is kept in r7 and the talk state in r8; the game keeps play in r8 and the talk state in r9, and
// unk_356's base follows. The animation changes, the 2/3 frame test and the text close already match.
void func_80BEF20C(EnAkindonuts* self, PlayState* play) {
    u8 talkState = Message_GetState(&play->msgCtx);
    s32 endFrame = FUN_00240c08(&self->skelAnime, sEnAkindonutsAnimationInfo[self->animIndex].animation);

    if (self->unk_356 == 40) {
        self->animIndex = ENAKINDONUTS_ANIM_5;
        FUN_00315444(&self->skelAnime, sEnAkindonutsAnimationInfo, ENAKINDONUTS_ANIM_5);
    }

    self->unk_356++;

    if (FUN_0022dc60(&self->skelAnime, endFrame, 2.0f / 3) && (self->animIndex == ENAKINDONUTS_ANIM_5)) {
        self->animIndex = ENAKINDONUTS_ANIM_6;
        FUN_00315444(&self->skelAnime, sEnAkindonutsAnimationInfo, ENAKINDONUTS_ANIM_6);
    }

    if ((talkState == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        if (self->unk_32C & 1) {
            self->unk_32C &= ~1;
            FUN_001d17fc(MessageMgr_Get()->window, 1);
            self->actionFunc = func_80BEF360;
        } else {
            self->unk_2DC(self, play);
        }
    }
}
#endif
}
