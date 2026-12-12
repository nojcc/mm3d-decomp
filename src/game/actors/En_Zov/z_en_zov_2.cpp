/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Zov/z_en_zov.c.
 * EnZov_Update, with func_80BD15A4 inlined. Function bodies as mm's but for `this`, which is `self` in C++
 * as in zeldaret/oot3d, and MM3D's: the actor is not inside a PictoActor, the oc set is FUN_002130a4, the
 * blink refill is FUN_001f7488, CutsceneManager_IsNext takes 0, CutsceneManager_Queue takes 1, and the
 * started cutscene is CutsceneManager_Start. Actor_TrackPlayer takes the focus position as Vec3fArg. */
#include "game/actors/En_Zov/z_en_zov.h"

extern "C" {

#ifdef NON_MATCHING
// 46 off, one word short (187 vs 188). The head and torso bases are in r7 and r9 here, r9 and r8 in the game,
// and the game keeps a second copy of self in r7 for Actor_IsFacingPlayer. The calls match.
static s32 func_80BD15A4(EnZov* self, PlayState* play) {
    if ((self->actor.xzDistToPlayer < 100.0f) && Player_IsFacingActor(&self->actor, 0x3000, play) &&
        Actor_IsFacingPlayer(&self->actor, 0x3000)) {
        return true;
    }
    return false;
}

void EnZov_Update(Actor* thisx, PlayState* play) {
    s32 pad;
    EnZov* self = (EnZov*)thisx;

    Actor_MoveWithGravity(&self->actor);
    Collider_UpdateCylinder(&self->actor, &self->collider);
    FUN_002130a4(play, &play->colChkCtx, &self->collider.base);
    Actor_UpdateBgCheckInfo(play, &self->actor, 10.0f, 10.0f, 10.0f, UPDBGCHECKINFO_FLAG_4);

    self->actionFunc(self, play);

    if (!Cutscene_IsCueInChannel(play, CS_CMD_ACTOR_CUE_504)) {
        self->unk_320 &= ~0x10;
    }

    if ((self->unk_320 & 1) && func_80BD15A4(self, play)) {
        Actor_TrackPlayer(play, &self->actor, &self->headRot, &self->torsoRot, self->actor.focus.pos);
    } else {
        if ((self->unk_320 & 0x10) && (self->animIndex == LULU_ANIM_LOOK_DOWN)) {
            Math_SmoothStepToS(&self->headRot.x, -0x1B58, 6, 0x1838, 0x64);
        } else {
            Math_SmoothStepToS(&self->headRot.x, 0, 6, 0x1838, 0x64);
        }
        Math_SmoothStepToS(&self->headRot.y, 0, 6, 0x1838, 0x64);
        Math_SmoothStepToS(&self->torsoRot.x, 0, 6, 0x1838, 0x64);
        Math_SmoothStepToS(&self->torsoRot.y, 0, 6, 0x1838, 0x64);
    }

    if (DECR(self->unk_2EE) == 0) {
        self->unk_2EE = FUN_001f7488(60, 60);
    }

    self->unk_DD0 = self->unk_2EE;
    if (self->unk_DD0 >= 3) {
        self->unk_DD0 = 0;
    }

    if ((self->csIdIndex != -1) && (CutsceneManager_GetCurrentCsId() != self->csIdList[self->csIdIndex])) {
        if ((self->csIdIndex == 0) && (CutsceneManager_GetCurrentCsId() == CS_ID_GLOBAL_TALK)) {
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
