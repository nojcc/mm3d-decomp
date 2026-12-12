/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Ani/z_en_ani.c.
 * EnAni_Update. Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and
 * MM3D's: only collider1 is updated (both still get an oc set, the second only while ANI_STATE_UNK is clear),
 * the oc set is FUN_002130a4, gravity is scaled by 2/3, and the cutscene calls take MM3D's extra argument.
 * Actor_TrackPlayer takes the focus position as Vec3fArg. */
#include "game/actors/En_Ani/z_en_ani.h"

extern "C" {

#ifdef NON_MATCHING
// 38 off, one word long (139 vs 138). play stays in r7 here and in r6 in the game. The velocity clamp is a
// vmovle plus a store; the game stores the terminal velocity with vstrcc. The 2/3 gravity step matches.
void EnAni_Update(Actor* thisx, PlayState* play) {
    EnAni* self = (EnAni*)thisx;

    Collider_UpdateCylinder(&self->actor, &self->collider1);
    FUN_002130a4(play, &play->colChkCtx, &self->collider1.base);
    if (!(self->stateFlags & ANI_STATE_UNK)) {
        FUN_002130a4(play, &play->colChkCtx, &self->collider2.base);
    }

    self->actor.velocity.y += self->actor.gravity * (2.0f / 3.0f);
    if (self->actor.velocity.y < self->actor.terminalVelocity) {
        self->actor.velocity.y = self->actor.terminalVelocity;
    }

    Actor_UpdatePos(&self->actor);
    Actor_UpdateBgCheckInfo(play, &self->actor, 0.0f, 0.0f, 0.0f, UPDBGCHECKINFO_FLAG_4);
    self->actionFunc(self, play);
    if ((self->actor.xzDistToPlayer < 100.0f) && !(self->stateFlags & ANI_STATE_CLIMBING)) {
        Actor_TrackPlayer(play, &self->actor, &self->headRot, &self->torsoRot, self->actor.focus.pos);
        self->torsoRot.x = self->torsoRot.y = self->torsoRot.z = 0;
    } else {
        Math_SmoothStepToS(&self->headRot.x, 0, 0x6, 0x1838, 0x64);
        Math_SmoothStepToS(&self->headRot.y, 0, 0x6, 0x1838, 0x64);
        Math_SmoothStepToS(&self->torsoRot.x, 0, 0x6, 0x1838, 0x64);
        Math_SmoothStepToS(&self->torsoRot.y, 0, 0x6, 0x1838, 0x64);
    }

    self->blinkFunc(self);
    if (self->stateFlags & ANI_STATE_FALLING) {
        if (self->actor.csId == CS_ID_NONE) {
            self->stateFlags &= ~ANI_STATE_FALLING;
        } else if (CutsceneManager_IsNext(self->actor.csId, 0)) {
            CutsceneManager_StartWithPlayerCs(self->actor.csId, &self->actor);
            self->actor.csId = CutsceneManager_GetAdditionalCsId(self->actor.csId);
            Camera_SetFocalActor(Play_GetCamera(play, CutsceneManager_GetCurrentSubCamId(self->actor.csId)),
                                 &self->actor);
        } else {
            CutsceneManager_Queue(self->actor.csId, 1);
        }
    }
}
#endif
}
