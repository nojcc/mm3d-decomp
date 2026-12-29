/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Gk/z_en_gk.c.
 * FUN_003593ec is mm's func_80B51970, with func_80B51398 and func_80B50954 inlined, and FUN_00359648 its func_80B51760.
 * `this` is `self`. MM3D's: the animations' ends are tested by FUN_0022dc60 at 2/3 speed (0x35957C, 0x3596A8).
 * FUN_003593ec clears flag 2 for animation 9 too (0x359460), CutsceneManager_Queue takes 1 (0x359498), and the cry is
 * 0x1000552 at the actor's position (0x3594FC). FUN_00359648 also goes from animation 9 to 11 (0x359728 to 0x359768).
 * The footsteps' frames are tested at 2/3 speed too (0x3595E0, 0x3595FC). */
#include "game/actors/En_Gk/z_en_gk.h"

extern "C" {

static void func_80B50954(EnGk* self) {
    if (FUN_004cfac0(&self->skelAnime, 0.0f, 2.0f / 3) || FUN_004cfac0(&self->skelAnime, 4.0f, 2.0f / 3)) {
        Actor_PlaySfx(&self->actor, 0x1000660);
    }
}

static void func_80B51398(EnGk* self, PlayState* play) {
    s16 endFrame = FUN_00240c08(&self->skelAnime, (struct AnimationHeader*)D_0067746C[ENGK_ANIM_9].animation);

    if ((self->animIndex == ENGK_ANIM_9) && FUN_0022dc60(&self->skelAnime, endFrame, 2.0f / 3)) {
        self->animIndex = ENGK_ANIM_10;
        FUN_00503698(&self->skelAnime, D_0067746C, ENGK_ANIM_10);
    }
}

void FUN_003593ec(EnGk* self, PlayState* play) {
    u8 talkState = Message_GetState(&play->msgCtx);

    if (((talkState == TEXT_STATE_DONE) || (talkState == TEXT_STATE_EVENT)) && Message_ShouldAdvance(play)) {
        if ((self->unk_31C == 0xE84) || (self->unk_31C == 0xE99)) {
            CutsceneManager_Stop(self->csId);
            self->csId = CutsceneManager_GetAdditionalCsId(self->csId);
            CutsceneManager_Queue(self->csId, 1);
            self->actionFunc = FUN_00266610;
            return;
        }

        if (self->unk_4E4 & 1) {
            self->unk_4E4 &= ~1;
            self->unk_4E4 &= ~4;
            if ((self->animIndex == ENGK_ANIM_10) || (self->animIndex == ENGK_ANIM_9)) {
                self->unk_4E4 &= ~2;
            }
            self->actionFunc = FUN_00359648;
            return;
        }

        self->unk_31C = FUN_003b93f4(self, play);
        Message_StartTextbox(play, self->unk_31C, &self->actor);
        if (self->unk_31C == 0xE80) {
            self->unk_4E4 |= 2;
        } else if (self->unk_31C == 0xE89) {
            self->actionFunc = FUN_0039a838;
        }
    }

    if (self->unk_4E4 & 2) {
        FUN_00486f04(&self->actor.world.pos, 0x1000552);
        if (self->animIndex != ENGK_ANIM_10) {
            if (self->animIndex != ENGK_ANIM_9) {
                self->animIndex = ENGK_ANIM_9;
                FUN_00503698(&self->skelAnime, D_0067746C, ENGK_ANIM_9);
            } else {
                func_80B51398(self, play);
            }
        }
    }

    Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 5, 0x1000, 0x100);
    self->actor.world.rot.y = self->actor.shape.rot.y;
    if (self->animIndex == ENGK_ANIM_6) {
        func_80B50954(self);
    }
}

void FUN_00359648(EnGk* self, PlayState* play) {
    s16 endFrame;

    if (self->animIndex == ENGK_ANIM_11) {
        endFrame = FUN_00240c08(&self->skelAnime, (struct AnimationHeader*)D_0067746C[self->animIndex].animation);
        if (FUN_0022dc60(&self->skelAnime, endFrame, 2.0f / 3.0f)) {
            self->animIndex = ENGK_ANIM_5;
            FUN_00503698(&self->skelAnime, D_0067746C, self->animIndex);
        }
    } else if (self->animIndex == ENGK_ANIM_10) {
        endFrame = FUN_00240c08(&self->skelAnime, (struct AnimationHeader*)D_0067746C[self->animIndex].animation);
        if (FUN_0022dc60(&self->skelAnime, endFrame, 2.0f / 3.0f)) {
            self->animIndex = ENGK_ANIM_11;
            FUN_00503698(&self->skelAnime, D_0067746C, self->animIndex);
        }
    } else {
        if (self->animIndex == ENGK_ANIM_9) {
            endFrame = FUN_00240c08(&self->skelAnime, (struct AnimationHeader*)D_0067746C[self->animIndex].animation);
            if (FUN_0022dc60(&self->skelAnime, endFrame, 2.0f / 3.0f)) {
                self->animIndex = ENGK_ANIM_11;
                FUN_00503698(&self->skelAnime, D_0067746C, self->animIndex);
            }
        }

        if (Flags_GetSwitch(play, ENGK_GET_SWITCH_FLAG(&self->actor))) {
            SET_WEEKEVENTREG(WEEKEVENTREG_40_40);
            self->actionFunc = FUN_00266610;
            return;
        }

        if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
            self->unk_4E4 |= 4;
            self->unk_31C = FUN_003b93f4(self, play);
            Message_StartTextbox(play, self->unk_31C, &self->actor);
            self->actionFunc = FUN_003593ec;
            if (self->unk_31C == 0xE81) {
                self->animIndex = ENGK_ANIM_0;
                self->unk_4E4 |= 2;
            }
        } else if (((self->actor.xzDistToPlayer < 100.0f) || self->actor.isLockedOn) &&
                   (gCommonData.entrance != 0xD010)) {
            Actor_OfferTalkNearColChkInfoCylinder(&self->actor, play);
        }

        if (self->unk_4E4 & 4) {
            Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 5, 0x1000, 0x100);
            self->actor.world.rot.y = self->actor.shape.rot.y;
        }
    }
}
}
