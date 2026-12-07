/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Js/z_en_js.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's animation
 * indices. EnJsSkeleton_MorphToLoop, func_80969688 and func_809696EC are
 * static: MM3D inlines them into func_8096A1E8. */
#include "game/actors/En_Js/z_en_js.h"

extern "C" {

s32 func_809692A8(s32 arg0) {
    switch (arg0) {
        case 1:
        case 2:
        case 3:
        case 4:
            if (func_80968E38(arg0) < arg0) {
                return false;
            }
            return true;

        case 5:
        case 6:
        case 7:
        case 8:
            if (func_80968E38(arg0) < (arg0 - 4)) {
                return false;
            }
            return true;

        default:
            return false;
    }
}

static void EnJsSkeleton_MorphToLoop(EnJsSkeleton* skeleton, struct AnimationHeader* animation, f32 morphFrames) {
    Animation_MorphToLoop(&skeleton->skelAnime, animation, morphFrames);
    skeleton->unk_89 = 0;
}

static void func_80969688(EnJs* self) {
    if (self->csIdIndex != -1) {
        if (CutsceneManager_GetCurrentCsId() == self->csIdList[self->csIdIndex]) {
            CutsceneManager_Stop(self->csIdList[self->csIdIndex]);
        }
        self->csIdIndex = -1;
    }
}

static void func_809696EC(EnJs* self, s16 csIdIndex) {
    func_80969688(self);
    self->csIdIndex = csIdIndex;
}

void func_8096A1E8(EnJs* self, PlayState* play) {
    if (SkelAnime_Update(&self->skeleton.skelAnime)) {
        EnJsSkeleton_MorphToLoop(&self->skeleton, ENJS_ANIM_STANDING, 0.0f);
    }
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->actor.flags &= ~ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
        self->actionFunc = func_8096A38C;
        Message_StartTextbox(play, 0x2208, &self->actor);
        SET_WEEKEVENTREG(WEEKEVENTREG_84_20);
        func_809696EC(self, 0);
    } else {
        Actor_OfferTalkExchange(&self->actor, play, 1000.0f, 1000.0f, PLAYER_IA_MINUS1);
    }
}

#ifdef NON_MATCHING
// 10 words off: MM3D loads csIdIndex into a register of its own for each csIdList[csIdIndex] read; here it reuses the
// argument register, which moves the address arithmetic.
void EnJs_Update(Actor* thisx, PlayState* play) {
    s32 pad;
    EnJs* self = (EnJs*)thisx;

    Collider_UpdateCylinder(&self->actor, &self->collider);
    FUN_002130a4(play, &play->colChkCtx, &self->collider.base);

    Actor_MoveWithGravity(&self->actor);
    Actor_UpdateBgCheckInfo(play, &self->actor, 40.0f, 25.0f, 40.0f, UPDBGCHECKINFO_FLAG_1 | UPDBGCHECKINFO_FLAG_4);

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
}
#endif
}
