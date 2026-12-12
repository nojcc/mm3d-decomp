/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Kakasi/z_en_kakasi.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's extra
 * CutsceneManager_IsNext and CutsceneManager_Queue arguments in EnKakasi_SetupRiseOutOfGround.
 * EnKakasi_DancingRemark takes the same extra argument, and its night and day-3 paths inline the two setups. */
#include "game/actors/En_Kakasi/z_en_kakasi.h"

extern "C" {

void func_8096FAAC(EnKakasi* self, PlayState* play) {
    if (self->subCamId != SUB_CAM_ID_DONE) {
        Math_ApproachF(&self->subCamEye.x, self->subCamEyeNext.x, 0.4f, 4.0f);
        Math_ApproachF(&self->subCamEye.y, self->subCamEyeNext.y, 0.4f, 4.0f);
        Math_ApproachF(&self->subCamEye.z, self->subCamEyeNext.z, 0.4f, 4.0f);

        Math_ApproachF(&self->subCamAt.x, self->subCamAtNext.x, 0.4f, 4.0f);
        Math_ApproachF(&self->subCamAt.y, self->subCamAtNext.y, 0.4f, 4.0f);
        Math_ApproachF(&self->subCamAt.z, self->subCamAtNext.z, 0.4f, 4.0f);

        Math_ApproachF(&self->subCamFov, self->subCamFovNext, 0.3f, 10.0f);

        Play_SetCameraAtEye(play, self->subCamId, &self->subCamAt, &self->subCamEye);
        Play_SetCameraFov(play, self->subCamId, self->subCamFov);
    }
}
#ifdef NON_MATCHING
// EnKakasi_Update is 12 words off: MM3D keeps thisx in r6 and play in r5, where this swaps them. It passes thisx, not
// &self->actor, to Actor_SetFocus, Actor_MoveWithGravity and Collider_UpdateCylinder (35 off with &self->actor), and
// reads its animation frames at 2/3 of mm's rate.
static void EnKakasi_CheckAnimationSfx(EnKakasi* self) {
    if ((self->animIndex == ENKAKASI_ANIM_SIDEWAYS_SHAKING) || (self->animIndex == ENKAKASI_ANIM_ARMS_CROSSED_STILL)) {
        if (FUN_0022dc60(&self->skelAnime, 1.0f, 2.0f / 3) || FUN_0022dc60(&self->skelAnime, 8.0f, 2.0f / 3)) {
            Actor_PlaySfx(&self->actor, NA_SE_EV_KAKASHI_SWING);
        }
    }
    if ((self->animIndex == ENKAKASI_ANIM_HOPPING_REGULAR) || (self->animIndex == ENKAKASI_ANIM_SLOWROLL)) {
        if (FUN_0022dc60(&self->skelAnime, 4.0f, 2.0f / 3) || FUN_0022dc60(&self->skelAnime, 8.0f, 2.0f / 3)) {
            Actor_PlaySfx(&self->actor, NA_SE_EV_KAKASHI_SWING);
        }
        if (FUN_0022dc60(&self->skelAnime, 1.0f, 2.0f / 3) || FUN_0022dc60(&self->skelAnime, 9.0f, 2.0f / 3) ||
            FUN_0022dc60(&self->skelAnime, 16.0f, 2.0f / 3)) {
            Actor_PlaySfx(&self->actor, NA_SE_IT_KAKASHI_JUMP);
        }
        if (FUN_0022dc60(&self->skelAnime, 18.0f, 2.0f / 3)) {
            Actor_PlaySfx(&self->actor, NA_SE_EV_KAKASHI_ROLL);
        }
    }
    if ((self->animIndex == ENKAKASI_ANIM_SPIN_REACH_OFFER) || (self->animIndex == ENKAKASI_ANIM_TWIRL)) {
        if (FUN_0022dc60(&self->skelAnime, 1.0f, 2.0f / 3)) {
            Actor_PlaySfx(&self->actor, NA_SE_EV_KAKASH_LONGI_ROLL);
        }
    }
}

void EnKakasi_Update(Actor* thisx, PlayState* play) {
    EnKakasi* self = (EnKakasi*)thisx;
    s32 pad;

    SkelAnime_Update(&self->skelAnime);
    if (self->actor.draw != NULL) {
        EnKakasi_CheckAnimationSfx(self);
    }

    self->actor.world.rot.y = self->actor.shape.rot.y;
    DECR(self->postTeachTimer);
    DECR(self->unk204);

    if (self->unkState196 != 5) {
        if ((self->unk1BC.x != 0.0f) || (self->unk1BC.z != 0.0f)) {
            Math_Vec3f_Copy(&self->actor.focus.pos, &self->unk1BC);
            self->actor.focus.pos.y += 10.0f;
            if (self->subCamId == SUB_CAM_ID_DONE) {
                Math_Vec3s_Copy(&self->actor.focus.rot, &self->actor.world.rot);
            } else {
                Math_Vec3s_Copy(&self->actor.focus.rot, &self->actor.home.rot);
            }
        }
    } else {
        Actor_SetFocus(thisx, self->unkHeight);
    }

    self->actionFunc(self, play);
    Actor_MoveWithGravity(thisx);
    Actor_UpdateBgCheckInfo(play, &self->actor, 50.0f, 50.0f, 100.0f,
                            UPDBGCHECKINFO_FLAG_4 | UPDBGCHECKINFO_FLAG_8 | UPDBGCHECKINFO_FLAG_10);
    if (self->actor.draw != NULL) {
        Collider_UpdateCylinder(thisx, &self->collider);
        CollisionCheck_SetAC(play, &play->colChkCtx, &self->collider.base);
        FUN_002130a4(play, &play->colChkCtx, &self->collider.base);
    }
}
#endif

void EnKakasi_SetupRiseOutOfGround(EnKakasi* self, PlayState* play) {
    s32 csIdIndex;

    csIdIndex = 0;
    if (self->aboveGroundStatus == ENKAKASI_ABOVE_GROUND_TYPE) {
        csIdIndex = 1;
    }

    if (CutsceneManager_GetCurrentCsId() == CS_ID_GLOBAL_TALK) {
        CutsceneManager_Stop(CS_ID_GLOBAL_TALK);
        CutsceneManager_Queue(self->csIdList[csIdIndex], 1);
    } else if (!CutsceneManager_IsNext(self->csIdList[csIdIndex], 0)) {
        CutsceneManager_Queue(self->csIdList[csIdIndex], 1);
    } else {
        CutsceneManager_StartWithPlayerCs(self->csIdList[csIdIndex], &self->actor);
        Actor_PlaySfx(&self->actor, NA_SE_EN_AKINDONUTS_HIDE);
        self->actor.draw = EnKakasi_Draw;
        self->unkState196 = 6;
        self->actionFunc = EnKakasi_RisingOutOfGround;
    }
}

void EnKakasi_RisenDialogue(EnKakasi* self, PlayState* play) {
    Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 5, 0x3E8, 0);

    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        Message_CloseTextbox(play);
        EnKakasi_SetupIdleRisen(self);
    }
}

void EnKakasi_IdleRisen(EnKakasi* self, PlayState* play) {
    Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 5, 0x3E8, 0);
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->actionFunc = EnKakasi_RisenDialogue;
    } else {
        Actor_OfferTalk(&self->actor, play, 70.0f);
    }
}

#ifdef NON_MATCHING
// 29 words off, one long. The save pointer and the day are loaded before the cutscene calls and kept in
// r7 and r6; armcc reloads them afterwards, which changes the push and the sub-camera store.
static void EnKakasi_SetupDigAway(EnKakasi* self) {
    if (self->animIndex != ENKAKASI_ANIM_SIDEWAYS_SHAKING) {
        EnKakasi_ChangeAnim(self, ENKAKASI_ANIM_SIDEWAYS_SHAKING);
    }
    self->subCamFovNext = 60.0f;
    self->subCamFov = 60.0f;
    self->unk_28C = 0;
    self->unk_2A0 = 0;
    Math_Vec3f_Copy(&self->unk22C, &self->actor.home.pos);
    self->unkState196 = 4;
    self->actionFunc = EnKakasi_DiggingAway;
}

static void EnKakasi_SetupDanceNightAway(EnKakasi* self) {
    Audio_PlaySubBgm(NA_BGM_SARIAS_SONG);
    self->unk_28C = 0;
    self->unk_2A0 = 0;
    self->subCamFov = 0.0f;
    self->subCamFovNext = 60.0f;
    EnKakasi_ChangeAnim(self, ENKAKASI_ANIM_TWIRL);
    Math_Vec3f_Copy(&self->unk22C, &self->actor.home.pos);
    Play_EnableMotionBlur(180);
    self->actionFunc = EnKakasi_DancingNightAway;
}

void EnKakasi_DancingRemark(EnKakasi* self, PlayState* play) {
    self->unkState196 = 3;
    if (CutsceneManager_GetCurrentCsId() == CS_ID_GLOBAL_TALK) {
        CutsceneManager_Stop(CS_ID_GLOBAL_TALK);
        CutsceneManager_Queue(self->csIdList[0], 1);
    } else if (!CutsceneManager_IsNext(self->csIdList[0], 0)) {
        CutsceneManager_Queue(self->csIdList[0], 1);
    } else {
        CutsceneManager_StartWithPlayerCs(self->csIdList[0], &self->actor);
        self->subCamId = CutsceneManager_GetCurrentSubCamId(self->actor.csId);
        if ((gCommonData.save.day == 3) && gCommonData.save.isNight) {
            EnKakasi_SetupDigAway(self);
        } else {
            EnKakasi_SetupDanceNightAway(self);
        }
    }
}
#endif
}
