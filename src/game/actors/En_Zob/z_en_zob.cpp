/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Zob/z_en_zob.c. Function bodies unchanged but for `this`, which is `self` in C++ as in
 * zeldaret/oot3d. func_80B9FD24 calls MM3D's EnZob_ChangeAnim, which takes mm's -5.0f morph frames as an argument.
 * func_80BA0C14 adds 133 and 20 (mm's 200 and 30, times 2/3), clamps above 1000 to 1000 (mm: above 999
 * to 999), and stores 0 where mm stores -1. It is FUN_00259368: three copies share its shape.
 * FUN_00576a18 sets its action to that function when cue 515's id is 2.
 * FUN_002ee9ec, mm's func_80BA09E0 (named FUN_: the game has 64 NOPs like it), only calls func_80B9F86C
 * (z_en_zob_6.cpp), the function after it; armlink's --branchnop made that tail call a NOP.
 * FUN_0032b668 is mm's EnZob_Destroy, by the destroy slot of the actor's profile (named FUN_: other functions share
 * its code shape). MM3D's also frees the skeleton (FUN_001fd148, 0x32B688). */
#include "game/actors/En_Zob/z_en_zob.h"

extern "C" {

void FUN_00382300(EnZob* self, PlayState* play) {
    Message_StartTextbox(play, 0x120C, &self->actor);
    self->actionFunc = func_80BA00BC;
}

void FUN_0030ea58(EnZob* self, PlayState* play) {
    Message_StartTextbox(play, 0x1211, &self->actor);
    self->actionFunc = func_80BA00BC;
}

void func_80B9FD24(EnZob* self, PlayState* play) {
    s32 cueChannel;
    s16 cueId;

    func_80B9F86C(self);

    if (Cutscene_IsCueInChannel(play, CS_CMD_ACTOR_CUE_500)) {
        self->csIdIndex = -1;
        cueChannel = Cutscene_GetCueChannel(play, CS_CMD_ACTOR_CUE_500);
        cueId = play->csCtx.actorCues[cueChannel]->id;

        if (self->cueId != cueId) {
            self->cueId = cueId;
            switch (cueId) {
                case 1:
                    EnZob_ChangeAnim(self, ENZOB_ANIM_8, ANIMMODE_LOOP, -5.0f);
                    break;

                case 2:
                    EnZob_ChangeAnim(self, ENZOB_ANIM_7, ANIMMODE_LOOP, -5.0f);
                    break;
            }
        }
    }
}

// mm's func_80BA0C14. Named FUN_00259368: three game copies share this code shape.
void FUN_00259368(EnZob* self, PlayState* play) {
    func_80B9F86C(self);

    if (self->unk_312 < 799) {
        self->unk_312 += 133;
    } else {
        self->unk_312 += 20;
    }

    if (self->unk_312 > 1000) {
        self->unk_312 = 1000;
    }

    if (Cutscene_IsCueInChannel(play, CS_CMD_ACTOR_CUE_515)) {
        if (play->csCtx.actorCues[Cutscene_GetCueChannel(play, CS_CMD_ACTOR_CUE_515)]->id == 1) {
            self->actionFunc = FUN_00576a18;
            self->unk_312 = 0;
        }
    } else {
        self->actionFunc = FUN_00576a18;
        self->unk_312 = 0;
    }
}

void FUN_00576a18(EnZob* self, PlayState* play) {
    func_80B9F86C(self);
    if (Cutscene_IsCueInChannel(play, CS_CMD_ACTOR_CUE_515) &&
        (play->csCtx.actorCues[Cutscene_GetCueChannel(play, CS_CMD_ACTOR_CUE_515)]->id == 2)) {
        self->actionFunc = FUN_00259368;
    }
}

#ifdef NON_MATCHING
// 2 words off, the game's length: the prologue's mov r4, r0 comes before mov r6, r1 in the game; armcc moves play
// first (as EnDs2n_Update). The Vec3fArg copy and the cutscene block match. Without mm's pad it is the same.
void EnZob_Update(Actor* thisx, PlayState* play) {
    s32 pad;
    EnZob* self = (EnZob*)thisx;

    Actor_MoveWithGravity(&self->actor);

    Collider_UpdateCylinder(&self->actor, &self->collider);
    FUN_002130a4(play, &play->colChkCtx, &self->collider.base);
    Actor_UpdateBgCheckInfo(play, &self->actor, 10.0f, 10.0f, 10.0f, UPDBGCHECKINFO_FLAG_4);

    self->actionFunc(self, play);

    if ((self->csIdIndex != -1) && (CutsceneManager_GetCurrentCsId() != self->csIdList[self->csIdIndex])) {
        if (CutsceneManager_GetCurrentCsId() == CS_ID_GLOBAL_TALK) {
            CutsceneManager_Stop(CS_ID_GLOBAL_TALK);
            CutsceneManager_Queue(self->csIdList[self->csIdIndex], 1);
        } else if (CutsceneManager_IsNext(self->csIdList[self->csIdIndex], 0)) {
            CutsceneManager_Start(self->csIdList[self->csIdIndex], &self->actor);
        } else {
            CutsceneManager_Queue(self->csIdList[self->csIdIndex], 1);
        }
    }

    if (self->unk_2F4 & 1) {
        Actor_TrackPlayer(play, &self->actor, &self->headRot, &self->torsoRot, self->actor.focus.pos);
    } else {
        Math_SmoothStepToS(&self->headRot.x, 0, 6, 0x1838, 0x64);
        Math_SmoothStepToS(&self->headRot.y, 0, 6, 0x1838, 0x64);
        Math_SmoothStepToS(&self->torsoRot.x, 0, 6, 0x1838, 0x64);
        Math_SmoothStepToS(&self->torsoRot.y, 0, 6, 0x1838, 0x64);
    }
}
#endif

void FUN_002ee9ec(EnZob* self, PlayState* play) {
    func_80B9F86C(self);
}

void FUN_0032b668(Actor* thisx, PlayState* play) {
    EnZob* self = (EnZob*)thisx;

    Collider_DestroyCylinder(play, &self->collider);
    FUN_001fd148(&self->skelAnime);
}
}
