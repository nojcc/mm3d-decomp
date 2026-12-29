/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_S_Goro/z_en_s_goro.c.
 * EnSGoro_ShopGoron_Talk and EnSGoro_SpringShrineGoron_Idle, with their animation helpers inlined. `this` is `self`.
 * MM3D's: the animations' ends are tested at 2/3 speed (0x29AE58), the skeleton's byte at +0x89 is set with each
 * animation (0x29AE80, 0x29B1D8), the shop's window is closed by FUN_001d17fc (0x29B110), and the archive of the other
 * object is handed to the skeleton (0x29B1B4 to 0x29B228). CopyF32 copies the last frame where the game copies it
 * through a core register (0x29B25C). */
#include "game/actors/En_S_Goro/z_en_s_goro.h"
#include "game/actors/En_Jg/z_en_jg.h"

extern "C" {

#ifdef NON_MATCHING
// About 56 words off: registers, and the order of the blocks that set the skeleton's byte (0x29AE90).
static void EnSGoro_ChangeAnim(AnimationInfoS* info, SkelAnime* skelAnime, s32 animIndex) {
    SubS_ChangeAnimationByInfoS(skelAnime, info, animIndex);
    skelAnime->unk_89 = (info->animation == (AnimationHeader*)9) || (info->animation == (AnimationHeader*)5);
}

static void EnSGoro_UpdateToHandtapAnimation(EnSGoro* self) {
    s16 endFrame = FUN_00240c0c(&self->skelAnime, sEnSGoroAnimationInfo[self->animIndex].animation);

    if ((self->animIndex != EN_S_GORO_ANIM_STAND_HANDTAP) && FUN_0022dc60(&self->skelAnime, endFrame, 2.0f / 3.0f)) {
        self->animIndex = EN_S_GORO_ANIM_STAND_HANDTAP;
        EnSGoro_ChangeAnim(sEnSGoroAnimationInfo, &self->skelAnime, self->animIndex);
    }
}

static void EnSGoro_UpdateSleepyAnimation(EnSGoro* self) {
    s16 endFrame = FUN_00240c0c(&self->skelAnime, sEnSGoroAnimationInfo[self->animIndex].animation);

    if (self->animIndex != EN_S_GORO_ANIM_SLEEPY) {
        if (FUN_0022dc60(&self->skelAnime, endFrame, 2.0f / 3.0f)) {
            self->animIndex = EN_S_GORO_ANIM_SLEEPY;
            EnSGoro_ChangeAnim(sEnSGoroAnimationInfo, &self->skelAnime, self->animIndex);
        }
    } else if (FUN_0022dc60(&self->skelAnime, endFrame, 2.0f / 3.0f)) {
        self->actionFlags &= ~EN_S_GORO_ACTIONFLAG_TIRED;
        self->animIndex = EN_S_GORO_ANIM_IDLE_STAND;
        EnSGoro_ChangeAnim(sEnSGoroAnimationInfo, &self->skelAnime, self->animIndex);
    }
}

static void EnSGoro_UpdateToIdleAnimation(EnSGoro* self) {
    s16 endFrame = FUN_00240c0c(&self->skelAnime, sEnSGoroAnimationInfo[self->animIndex].animation);

    if ((self->animIndex != EN_S_GORO_ANIM_IDLE_STAND) && FUN_0022dc60(&self->skelAnime, endFrame, 2.0f / 3.0f)) {
        self->animIndex = EN_S_GORO_ANIM_IDLE_STAND;
        EnSGoro_ChangeAnim(sEnSGoroAnimationInfo, &self->skelAnime, self->animIndex);
    }
}

void EnSGoro_ShopGoron_Talk(EnSGoro* self, PlayState* play) {
    u8 talkState = Message_GetState(&play->msgCtx);

    if (self->actionFlags & EN_S_GORO_ACTIONFLAG_HANDTAP) {
        EnSGoro_UpdateToHandtapAnimation(self);
    } else if (self->actionFlags & EN_S_GORO_ACTIONFLAG_TIRED) {
        EnSGoro_UpdateSleepyAnimation(self);
    } else {
        EnSGoro_UpdateToIdleAnimation(self);
    }

    if (talkState == TEXT_STATE_DONE) {
        if (Message_ShouldAdvance(play)) {
            if (self->actionFlags & EN_S_GORO_ACTIONFLAG_LASTMESSAGE) {
                self->actionFlags &= ~EN_S_GORO_ACTIONFLAG_LASTMESSAGE;
                self->actionFlags &= ~EN_S_GORO_ACTIONFLAG_ENGAGED;
                self->textId = 0;
                self->actionFunc = FUN_0029b31c;
                return;
            }
            self->textId = FUN_0048a758(self, play);
            Message_StartTextbox(play, self->textId, &self->actor);
        }
    } else if ((talkState == TEXT_STATE_CHOICE) && Message_ShouldAdvance(play)) {
        switch (Message_GetChoiceIndex()) {
            case 0:
                self->bombbuyFlags |= EN_S_GORO_BOMBBUYFLAG_YESBUY;
                break;
            case 1:
                Audio_PlaySfx_MessageCancel();
                self->bombbuyFlags &= ~EN_S_GORO_BOMBBUYFLAG_YESBUY;
                break;
        }

        self->textId = FUN_0048a758(self, play);
        if ((self->textId == 0x675) || (self->textId == 0x676)) {
            FUN_001d17fc(MessageMgr_Get()->window, 1);
            Actor_OfferGetItem(&self->actor, play, 52, 300.0f, 300.0f);
            self->actionFunc = FUN_0032f3c8;
        } else {
            Message_StartTextbox(play, self->textId, &self->actor);
        }
    }

    Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 5, 0x1000, 0x100);
    self->actor.world.rot.y = self->actor.shape.rot.y;
}
#endif

#ifdef NON_MATCHING
// 2 words off: the last frame is copied through r1 (0x29B25C), not r0.
static s32 EnSGoro_UpdateCheerAnimation(EnSGoro* self, PlayState* play) {
    if (self->animIndex == EN_S_GORO_ANIM_IDLE_STAND) {
        if (((EnJg*)self->otherGoron)->flags & 1) {
            self->objectSlot = Object_GetSlot(&play->objectCtx, 0x1D8);
            if (self->objectSlot >= 0) {
                self->skelAnime.zarInfo = FUN_00222240(self->objectSlot, play);
                self->animIndex = EN_S_GORO_ANIM_TAISOU_CHEER;
                EnSGoro_ChangeAnim(sEnSGoroAnimationInfo, &self->skelAnime, self->animIndex);
                return true;
            }
        }
    } else if ((self->animIndex == EN_S_GORO_ANIM_TAISOU_CHEER) && !(((EnJg*)self->otherGoron)->flags & 1)) {
        self->objectSlot = Object_GetSlot(&play->objectCtx, 0xA1);
        if (self->objectSlot >= 0) {
            self->skelAnime.zarInfo = FUN_00222240(self->objectSlot, play);
            self->animIndex = EN_S_GORO_ANIM_IDLE_STAND;
            EnSGoro_ChangeAnim(sEnSGoroAnimationInfo, &self->skelAnime, self->animIndex);
            CopyF32(&self->skelAnime.unk_3C.curFrame, &self->skelAnime.unk_3C.endFrame);
            return true;
        }
    }
    return false;
}

void EnSGoro_SpringShrineGoron_Idle(EnSGoro* self, PlayState* play) {
    if ((EN_S_GORO_GET_MAIN_TYPE(&self->actor) == 8) || !EnSGoro_UpdateCheerAnimation(self, play)) {
        if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
            self->actionFlags |= EN_S_GORO_ACTIONFLAG_ENGAGED;
            self->textId = EnSGoro_ShrineGoron_NextTextId(self, play);
            Message_StartTextbox(play, self->textId, &self->actor);
            self->actionFunc = EnSGoro_SpringShrineGoron_Talk;
        } else if ((self->actor.xzDistToPlayer < 250.0f) || self->actor.isLockedOn) {
            Actor_OfferTalkNearColChkInfoCylinder(&self->actor, play);
        }
        Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.home.rot.y, 5, 0x1000, 0x100);
        self->actor.world.rot.y = self->actor.shape.rot.y;
    }
}
#endif
}
