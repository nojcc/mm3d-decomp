/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Jg/z_en_jg.c.
 * EnJg_AlternateTalkOrWalkInPlace is mm's, but for `this`, which is `self`. MM3D's: the surprise
 * start advances with FUN_0022dc60 of the last frame at 2/3 speed, and closing the text is
 * FUN_001d17fc(MessageMgr_Get()->window, 1) rather than the two msgCtx stores.
 */
#include "game/actors/En_Jg/z_en_jg.h"

extern "C" {

void EnJg_AlternateTalkOrWalkInPlace(EnJg* self, PlayState* play) {
    u8 talkState = Message_GetState(&play->msgCtx);
    s16 endFrame = FUN_00240c08(&self->skelAnime, sEnJgAnimationInfo[self->animIndex].animation);

    if (self->animIndex == EN_JG_ANIM_SURPRISE_START) {
        if (FUN_0022dc60(&self->skelAnime, endFrame, 2.0f / 3)) {
            self->animIndex = EN_JG_ANIM_SURPRISE_LOOP;
            SubS_ChangeAnimationByInfoS(&self->skelAnime, sEnJgAnimationInfo, self->animIndex);
        }
    } else if (self->animIndex == EN_JG_ANIM_SURPRISE_LOOP) {
        if ((talkState == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
            FUN_001d17fc(MessageMgr_Get()->window, 1);
            self->flags &= ~FLAG_LOOKING_AT_PLAYER;
            self->animIndex = EN_JG_ANIM_WALK;
            SubS_ChangeAnimationByInfoS(&self->skelAnime, sEnJgAnimationInfo, self->animIndex);
            self->actionFunc = EnJg_Walk;
        }
    } else if (self->animIndex == EN_JG_ANIM_WALK) {
        Math_ApproachF(&self->actor.speed, 0.0f, 0.2f, 1.0f);
        EnJg_CheckIfTalkingToPlayerAndHandleFreezeTimer(self, play);
    }
}
}
