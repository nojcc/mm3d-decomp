/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Hg/z_en_hg.c: EnHg_SetupChasePlayer,
 * which MM3D calls out of line from EnHg_ChasePlayerWait (z_en_hg.cpp), and EnHg_Wait, which inlines it. Bodies as mm's
 * but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: the animation changes through
 * Actor_ChangeAnimationByInfo with the actor first (FUN_0043f6ec), the scream's cutscene frames are 30 and 90 (mm's 20
 * and 60; 20 fps to 30 fps), and NA_SE_EN_HALF_REDEAD_SURPRISE is MM3D's id. */
#include "game/actors/En_Hg/z_en_hg.h"

extern "C" {

void EnHg_SetupChasePlayer(EnHg* self) {
    FUN_0043f6ec(&self->actor, &self->skelAnime, sEnHgAnimationInfo, HG_ANIM_LURCH_FORWARD);
    self->actionFunc = EnHg_ChasePlayer;
}

void EnHg_Wait(EnHg* self, PlayState* play) {
    if (self->actor.colChkInfo.health == 1) {
        if ((self->actor.xzDistToPlayer < 200.0f) && (self->actor.playerHeightRel < 40.0f) &&
            !Cutscene_IsCueInChannel(play, CS_CMD_ACTOR_CUE_483)) {
            EnHg_SetupChasePlayer(self);
        }
        if ((gCommonData.sceneLayer == 0) && (play->csCtx.scriptIndex == 0) &&
            ((play->csCtx.curFrame == 30) || (play->csCtx.curFrame == 90))) {
            Actor_PlaySfx(&self->actor, NA_SE_EN_HALF_REDEAD_SURPRISE);
        }
    }
}
}
