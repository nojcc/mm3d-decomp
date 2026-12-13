/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Jg/z_en_jg.c. In its own unit: the other z_en_jg files have statics.
 * The ice is tested for NULL before its update (mm reads update unconditionally). The thaw frame is
 * FUN_0022dc60 of frame 0 at 2/3 speed. The freeze lasts 1500 frames (mm's 1000, scaled for 30 fps).
 * Talking sets the action to FUN_0039c330 (mm's EnJg_EndFrozenInteraction). EnJg_Idle is the nop at
 * 0x246178, immediately before EnJg_CheckIfTalkingToPlayerAndHandleFreezeTimer.
 * EnJg_FrozenIdle does not match yet (NON_MATCHING). */
#include "game/actors/En_Jg/z_en_jg.h"

extern "C" {

#ifdef NON_MATCHING
// 35 off, one short. The talk-accepted path stores its action and returns on its own; this shares that store
// with the walk path, so the locked-on test sits in the middle of the thaw instead of after it.
void EnJg_FrozenIdle(EnJg* self, PlayState* play) {
    if ((self->icePoly != NULL) && (self->icePoly->update != NULL)) {
        if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
            Message_StartTextbox(play, 0x236, &self->actor);
            self->actionFunc = FUN_0039c330;
        } else if (self->actor.isLockedOn) {
            Actor_OfferTalkNearColChkInfoCylinder(&self->actor, play);
        }
    } else {
        self->icePoly = NULL;
        if (self->animIndex == EN_JG_ANIM_FROZEN_LOOP) {
            if (FUN_0022dc60(&self->skelAnime, 0.0f, 2.0f / 3)) {
                self->animIndex = EN_JG_ANIM_IDLE;
                if (self->textId == 0xDAC) {
                    SubS_ChangeAnimationByInfoS(&self->skelAnime, sEnJgAnimationInfo, self->animIndex);
                    self->actionFunc = EnJg_Idle;
                } else {
                    self->freezeTimer = 1500;
                    SubS_ChangeAnimationByInfoS(&self->skelAnime, sEnJgAnimationInfo, self->animIndex);
                    self->actionFunc = EnJg_Walk;
                }
            }
        }
    }
}
#endif
}
