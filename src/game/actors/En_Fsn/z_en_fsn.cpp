/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Fsn/z_en_fsn.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's
 * CutsceneManager_Queue and CutsceneManager_IsNext, which take a second argument (1 and 0). FUN_00398828 is mm's
 * EnFsn_PlayerCannotBuy; other game functions share its code, so it keeps an address name.
 * FUN_002dd584 (0x2DD584) is mm's EnFsn_Haggle. MM3D's: the animations are tested through FUN_004cfac0 and
 * FUN_0022dc60 at 2/3 (0x2DD5FC, 0x2DD694), the end of the offer too, so there is no current frame (0x2DD684); the
 * stamp is heard at frames 26 and 22 (0x2DD5F4, 0x2DD6D4; mm's 18 and 28), by its own sound id (0x2DD704). */
#include "game/actors/En_Fsn/z_en_fsn.h"

extern "C" {

void EnFsn_LookToShelf(EnFsn* self, PlayState* play) {
    if (self->cutsceneState == ENFSN_CUTSCENESTATE_PLAYING) {
        CutsceneManager_Stop(self->csId);
        if (CutsceneManager_GetCurrentCsId() == CS_ID_GLOBAL_TALK) {
            CutsceneManager_Stop(CS_ID_GLOBAL_TALK);
        }
        self->csId = self->lookToShelfCsId;
        CutsceneManager_Queue(self->csId, 1);
        self->cutsceneState = ENFSN_CUTSCENESTATE_WAITING;
    } else if (self->cutsceneState == ENFSN_CUTSCENESTATE_WAITING) {
        if (CutsceneManager_IsNext(self->csId, 0)) {
            CutsceneManager_StartWithPlayerCsAndSetFlag(self->csId, &self->actor);
            self->cutsceneState = ENFSN_CUTSCENESTATE_PLAYING;
            EnFsn_UpdateCursorPos(self, play);
            self->actionFunc = EnFsn_BrowseShelf;
            Message_ContinueTextbox(play, self->items[self->cursorIndex]->actor.textId);
        } else {
            CutsceneManager_Queue(self->csId, 1);
        }
    }
}

void FUN_002dd584(EnFsn* self, PlayState* play) {
    s16 endFrame = FUN_00240c0c(&self->skelAnime, sEnFsnAnimationInfo[self->animIndex].animation);

    if (self->flags & ENFSN_ANGRY) {
        self->flags &= ~ENFSN_ANGRY;
        self->animIndex = FSN_ANIM_SLAM_COUNTER_LOOP;
        SubS_ChangeAnimationByInfoS(&self->skelAnime, sEnFsnAnimationInfo, self->animIndex);
    } else {
        if ((self->animIndex == FSN_ANIM_SLAM_COUNTER_LOOP) && FUN_004cfac0(&self->skelAnime, 26.0f, 2.0f / 3)) {
            Actor_PlaySfx(&self->actor, 0x10003E9);
        }
        if (self->flags & ENFSN_CALM_DOWN) {
            self->flags &= ~ENFSN_CALM_DOWN;
            self->animIndex = FSN_ANIM_HANDS_ON_COUNTER_LOOP;
            SubS_ChangeAnimationByInfoS(&self->skelAnime, sEnFsnAnimationInfo, self->animIndex);
        } else if (self->flags & ENFSN_OFFER_FINAL_PRICE) {
            self->flags &= ~ENFSN_OFFER_FINAL_PRICE;
            self->animIndex = FSN_ANIM_MAKE_OFFER;
            SubS_ChangeAnimationByInfoS(&self->skelAnime, sEnFsnAnimationInfo, self->animIndex);
        } else {
            if (self->animIndex == FSN_ANIM_MAKE_OFFER) {
                if (FUN_0022dc60(&self->skelAnime, endFrame, 2.0f / 3)) {
                    self->animIndex = FSN_ANIM_HANDS_ON_COUNTER_LOOP;
                    SubS_ChangeAnimationByInfoS(&self->skelAnime, sEnFsnAnimationInfo, self->animIndex);
                } else {
                    if (FUN_004cfac0(&self->skelAnime, 22.0f, 2.0f / 3)) {
                        Actor_PlaySfx(&self->actor, 0x10003E9);
                    }
                    return;
                }
            }
            if (!(self->flags & ENFSN_HAGGLE)) {
                self->actionFunc = FUN_00425a58;
            }
        }
    }
}

void FUN_00398828(EnFsn* self, PlayState* play) {
    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        self->actionFunc = self->prevActionFunc;
        Message_ContinueTextbox(play, self->items[self->cursorIndex]->actor.textId);
    }
}
}
