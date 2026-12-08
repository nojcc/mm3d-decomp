/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Syateki_Wf/z_en_syateki_wf.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's:
 * EnSyatekiWf_WaitToMove waits until waitTimer is over 15 (mm waits 11 frames, at 30 frames a second: `> 15` where
 * mm has `>= 11`), and EnSyatekiWf_SetupRun changes animation with Actor_ChangeAnimationByInfo2 and an animation
 * index table (D_00684A0C, mm's sAnimationInfo). EnSyatekiWf_InitPathStart and EnSyatekiWf_SetupWaitToMove are
 * static: MM3D inlines them. EnSyatekiWf_SetupRun is inlined in EnSyatekiWf_WaitToMove too, but EnSyatekiWf_Howl
 * (z_en_syateki_wf_2.cpp) calls its out-of-line copy. */
#include "game/actors/En_Syateki_Wf/z_en_syateki_wf.h"
#include "game/actors/En_Syateki_Man/z_en_syateki_man.h"

extern "C" {

static void EnSyatekiWf_InitPathStart(EnSyatekiWf* self) {
    Vec3f targetPos;

    self->actor.world.pos.x = self->pathPoints[0].x;
    self->actor.world.pos.y = self->pathPoints[0].y;
    self->actor.world.pos.z = self->pathPoints[0].z;
    targetPos.x = self->pathPoints[self->currentPointIndex].x;
    targetPos.y = self->pathPoints[self->currentPointIndex].y;
    targetPos.z = self->pathPoints[self->currentPointIndex].z;
    self->actor.world.rot.y = self->actor.shape.rot.y = Math_Vec3f_Yaw(&self->actor.world.pos, &targetPos);
}

static void EnSyatekiWf_SetupWaitToMove(EnSyatekiWf* self) {
    self->actionFunc = EnSyatekiWf_WaitToMove;
}

void EnSyatekiWf_WaitForSignal(EnSyatekiWf* self, PlayState* play) {
    EnSyatekiMan* syatekiMan;

    if (self->actor.parent != NULL) {
        syatekiMan = (EnSyatekiMan*)self->actor.parent;
        if ((syatekiMan->shootingGameState == SG_GAME_STATE_RUNNING) && (self->isActive == true)) {
            EnSyatekiWf_InitPathStart(self);
            EnSyatekiWf_SetupWaitToMove(self);
        } else if (syatekiMan->wolfosFlags & (1 << SG_WOLFOS_GET_INDEX(&self->actor))) {
            self->isActive = true;
        }
    }
}

void EnSyatekiWf_SetupRun(EnSyatekiWf* self) {
    Actor_ChangeAnimationByInfo2(&self->skelAnime, D_00684A0C, SG_WOLFOS_ANIM_RUN);
    self->actor.speed = 10.0f;
    self->actor.world.rot.y = self->actor.shape.rot.y;
    self->actor.draw = EnSyatekiWf_Draw;
    self->actionFunc = EnSyatekiWf_Run;
}

void EnSyatekiWf_WaitToMove(EnSyatekiWf* self, PlayState* play) {
    if (self->waitTimer > 15) {
        Actor_PlaySfx(self->actor.parent, NA_SE_EN_WOLFOS_APPEAR);
        self->waitTimer = 0;
        EnSyatekiWf_SetupRun(self);
    } else {
        self->waitTimer++;
    }
}
}
