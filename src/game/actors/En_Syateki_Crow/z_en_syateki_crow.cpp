/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Syateki_Crow/z_en_syateki_crow.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's:
 * - EnSyatekiCrow_Fly updates the skeleton with FUN_004cfab0 (a SkelAnime_Update copy) and cries when the Shooting
 *   Gallery Man's guayAppearTimer is a multiple of 135 (mm's 90: 20 to 30 frames a second).
 * - EnSyatekiCrow_Init makes the skeleton with FUN_00222064, kills a Guay whose index is `> 0x7F` (mm's `>= 0x80`)
 *   and sets deathTimer to 30 (mm's 20).
 * - EnSyatekiCrow_SetupWaitToMove is static: MM3D inlines it into EnSyatekiCrow_WaitForSignal.
 * - FUN_004bc000 (mm's EnSyatekiCrow_Destroy) also frees the skeleton (0x4BC024).
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6).
 */
#include "game/actors/En_Syateki_Crow/z_en_syateki_crow.h"
#include "game/actors/En_Syateki_Man/z_en_syateki_man.h"

extern "C" {

#ifdef NON_MATCHING
// 9 words off: the game loads 3.0f before curFrame and computes the yOffset in s0/s1/s2, armcc in s0..s3 the other way
// round (operand orders and ABS tried).
void EnSyatekiCrow_Fly(EnSyatekiCrow* self, PlayState* play) {
    Vec3f targetPoint;
    f32 distToTarget;
    EnSyatekiMan* syatekiMan = (EnSyatekiMan*)self->actor.parent;

    if (syatekiMan->shootingGameState != SG_GAME_STATE_RUNNING) {
        EnSyatekiCrow_SetupWaitForSignal(self);
        return;
    }

    targetPoint.x = self->pathPoints[self->currentPointIndex].x;
    targetPoint.y = self->pathPoints[self->currentPointIndex].y;
    targetPoint.z = self->pathPoints[self->currentPointIndex].z;

    distToTarget = Math_Vec3f_DistXZ(&self->actor.world.pos, &targetPoint);
    self->yawTarget = Math_Vec3f_Yaw(&self->actor.world.pos, &targetPoint);
    self->pitchTarget = Math_Vec3f_Pitch(&self->actor.world.pos, &targetPoint);

    if (distToTarget > 100.0f) {
        Math_SmoothStepToS(&self->actor.world.rot.y, self->yawTarget, 5, 0x3000, 0x100);
        self->actor.shape.rot.y = self->actor.world.rot.y;
        Math_SmoothStepToS(&self->actor.shape.rot.x, self->pitchTarget, 5, 0x3000, 0x100);
        self->actor.world.rot.x = -self->actor.shape.rot.x;
    } else if (self->currentPointIndex < (self->maxPointIndex - 1)) {
        self->currentPointIndex++;
    } else {
        self->isActive = false;
        syatekiMan->guayFlags &= ~(1 << SG_GUAY_GET_INDEX(&self->actor));
        EnSyatekiCrow_SetupWaitForSignal(self);
    }

    FUN_004cfab0(&self->skelAnime);
    self->actor.shape.yOffset = (fabsf(self->skelAnime.unk_3C.curFrame - 3.0f) * 150.0f) + 1700.0f;
    if ((syatekiMan->guayAppearTimer % 135) == 0) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_KAICHO_CRY);
    }
}
#endif

#ifdef NON_MATCHING
// 23 words off: the path loop's registers (the game's r3/ip, armcc's r2/r1), the skeleton call's stack arguments (the
// game stores two with stm) and the radius copy's load order.
void EnSyatekiCrow_Init(Actor* thisx, PlayState* play2) {
    PlayState* play = play2;
    EnSyatekiCrow* self = (EnSyatekiCrow*)thisx;
    Path* path;
    EnSyatekiMan* syatekiMan = (EnSyatekiMan*)self->actor.parent;
    s32 i;

    path = syatekiMan->path;
    while (path->customValue != SG_PATH_TYPE_GUAY) {
        path = &play->setupPathList[path->additionalPathIndex];
    }

    for (i = 0; i < SG_GUAY_GET_INDEX(&self->actor); i++) {
        path = &play->setupPathList[path->additionalPathIndex];
    }

    Actor_ProcessInitChain(&self->actor, sEnSyatekiCrowInitChain);
    FUN_00222064(&self->actor, play, &self->skelAnime, 0, 0, self->jointTable, self->morphTable, SG_GUAY_LIMB_COUNT);
    Collider_InitJntSph(play, &self->collider);
    Collider_SetJntSph(play, &self->collider, &self->actor, &sEnSyatekiCrowJntSphInit, self->colliderElements);
    CopyF32(&self->collider.elements[0].dim.worldSphere.radius,
            &sEnSyatekiCrowJntSphInit.elements[0].dim.modelSphere.radius);
    ActorShape_Init(&self->actor.shape, 2000.0f, ActorShadow_DrawCircle, 20.0f);

    if ((path == NULL) || (SG_GUAY_GET_INDEX(&self->actor) > 0x7F)) {
        Actor_Kill(&self->actor);
        return;
    }

    self->pathPoints = (Vec3s*)Lib_SegmentedToVirtual(path->points);
    self->currentPointIndex = 1;
    self->maxPointIndex = path->count;
    self->deathTimer = 30;
    self->waitTimer = 0;
    EnSyatekiCrow_SetupWaitForSignal(self);
}
#endif

static void EnSyatekiCrow_SetupWaitToMove(EnSyatekiCrow* self) {
    Vec3f targetPos;

    self->actor.world.pos.x = self->pathPoints[0].x;
    self->actor.world.pos.y = self->pathPoints[0].y;
    self->actor.world.pos.z = self->pathPoints[0].z;
    targetPos.x = self->pathPoints[self->currentPointIndex].x;
    targetPos.y = self->pathPoints[self->currentPointIndex].y;
    targetPos.z = self->pathPoints[self->currentPointIndex].z;
    self->actor.world.rot.y = self->actor.shape.rot.y = Math_Vec3f_Yaw(&self->actor.world.pos, &targetPos);
    self->actor.world.rot.x = self->actor.shape.rot.x = Math_Vec3f_Pitch(&self->actor.world.pos, &targetPos);
    self->actor.draw = EnSyatekiCrow_Draw;
    self->actionFunc = EnSyatekiCrow_WaitToMove;
}

void EnSyatekiCrow_WaitForSignal(EnSyatekiCrow* self, PlayState* play) {
    EnSyatekiMan* syatekiMan = (EnSyatekiMan*)self->actor.parent;

    if ((syatekiMan->shootingGameState == SG_GAME_STATE_RUNNING) && (self->isActive == true) &&
        (syatekiMan->guayFlags & (1 << SG_GUAY_GET_INDEX(&self->actor)))) {
        EnSyatekiCrow_SetupWaitToMove(self);
    } else if (syatekiMan->shootingGameState != SG_GAME_STATE_RUNNING) {
        self->isActive = true;
    }

    if ((syatekiMan->guayFlags == 0) && (syatekiMan->guayFlags == 0)) {
        self->isActive = true;
    }
}

// 0x4BC000, mm's EnSyatekiCrow_Destroy by the destroy slot of the actor's profile (0x684344).
void FUN_004bc000(Actor* thisx, PlayState* play) {
    EnSyatekiCrow* self = (EnSyatekiCrow*)thisx;

    Collider_DestroyJntSph(play, &self->collider);
    FUN_001fd148(&self->skelAnime);
}
}
