/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Danpeilift/z_obj_danpeilift.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d. mm's ObjDanpeilift_Update is
 * FUN_004a9ed0: the game has two byte-identical copies of its code (0x4A9ED0, 0x4CE054). FUN_004ec7dc is mm's
 * DynaPolyActor_IsPlayerOnTop and FUN_004e9810 DynaPoly_EnableCollision. ObjDanpeilift_Init's mesh is
 * FUN_00334434(actor, play, 0) where mm's is object_obj_danpeilift_Colheader_000BA0, and it makes the model with
 * func_003B9C2C(actor, play, 0, 1) before the bgId check; mm's ObjDanpeilift_DoNothing is FUN_00284a58, a bare return.
 * ObjDanpeilift_Move moves by 2/3 of the velocity a frame and waits 15 frames (mm's 10), for 30 frames a second;
 * FUN_004d66a0 is mm's DynaPoly_DisableCollision. ObjDanpeilift_UpdatePosition is static: MM3D inlines it.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6).
 */
#include "game/actors/Obj_Danpeilift/z_obj_danpeilift.h"

extern "C" {

static void ObjDanpeilift_UpdatePosition(ObjDanpeilift* self, s32 index) {
    Math_Vec3s_ToVec3f(&self->dyna.actor.world.pos, &self->pathPoints[index]);
}

void ObjDanpeilift_Init(Actor* thisx, PlayState* play) {
    Path* path;
    ObjDanpeiliftActionFunc tempActionFunc;
    ObjDanpeilift* self = (ObjDanpeilift*)thisx;

    Actor_ProcessInitChain(&self->dyna.actor, sObjDanpeiliftInitChain);
    self->dyna.actor.shape.rot.x = 0;
    self->dyna.actor.world.rot.x = 0;
    self->dyna.actor.shape.rot.z = 0;
    self->dyna.actor.world.rot.z = 0;
    DynaPolyActor_Init(&self->dyna, DYNA_TRANSFORM_POS);
    DynaPolyActor_LoadMesh(play, &self->dyna, (CollisionHeader*)FUN_00334434(&self->dyna.actor, play, 0));
    self->model = func_003B9C2C(&self->dyna.actor, play, 0, 1);
    if (self->dyna.bgId == BG_ACTOR_MAX) {
        Actor_Kill(&self->dyna.actor);
        return;
    }

    self->speed = OBJDANPEILIFT_GET_SPEED(thisx);
    if (self->speed < 0.0f) {
        self->speed = -self->speed;
    }
    if (self->speed < 0.01f) {
        self->actionFunc = FUN_00284a58;
    } else {
        path = &play->setupPathList[OBJDANPEILIFT_GET_PATH_INDEX(thisx)];
        self->curPoint = OBJDANPEILIFT_GET_STARTING_POINT(thisx);
        self->endPoint = path->count - 1;
        self->direction = 1;
        self->pathPoints = (Vec3s*)Lib_SegmentedToVirtual(path->points);
        ObjDanpeilift_UpdatePosition(self, self->curPoint);
        self->actionFunc = ObjDanpeilift_Move;
    }
}

#ifdef NON_MATCHING
// 42 words off: the game loads 0.1f/2.0f before 0.03f for the slow-down target, adds the scaled velocity with
// vldmia/vstmia on the whole position (compiler: struct-vfp), and swaps the registers of the teleport compare.
// isTeleporting is computed before the curPoint step (in mm's order: 93 off), as run 8 found for ObjRaillift_Move.
void ObjDanpeilift_Move(ObjDanpeilift* self, PlayState* play) {
    Actor* thisx = &self->dyna.actor;
    Vec3f nextPoint;
    f32 speed;
    f32 target;
    f32 step;
    s32 isTeleporting;
    s32 isPosUpdated;
    Vec3s* endPoint;

    Math_Vec3s_ToVec3f(&nextPoint, self->pathPoints + self->curPoint + self->direction);
    Math_Vec3f_Diff(&nextPoint, &thisx->world.pos, &thisx->velocity);
    speed = Math3D_Vec3fMagnitude(&thisx->velocity);
    if ((speed < (self->speed * 8.0f)) && (self->speed > 2.0f)) {
        target = ((self->speed - 2.0f) * 0.1f) + 2.0f;
        step = self->speed * 0.03f;
    } else {
        target = self->speed;
        step = self->speed * 0.16f;
    }

    Math_StepToF(&thisx->speed, target, step);
    if ((thisx->speed + 0.05f) < speed) {
        Math_Vec3f_Scale(&thisx->velocity, thisx->speed / speed);
        thisx->world.pos.x += thisx->velocity.x * (2.0f / 3.0f);
        thisx->world.pos.y += thisx->velocity.y * (2.0f / 3.0f);
        thisx->world.pos.z += thisx->velocity.z * (2.0f / 3.0f);
    } else {
        isTeleporting = OBJDANPEILIFT_SHOULD_TELEPORT(thisx);
        self->curPoint += self->direction;
        thisx->speed *= 0.4f;
        isPosUpdated = true;
        if (((self->curPoint >= self->endPoint) && (self->direction > 0)) ||
            ((self->curPoint <= 0) && (self->direction < 0))) {
            if (!isTeleporting) {
                self->direction = -self->direction;
                self->waitTimer = 15;
                self->actionFunc = ObjDanpeilift_Wait;
            } else {
                endPoint = &self->pathPoints[self->endPoint];
                self->curPoint = self->direction > 0 ? 0 : self->endPoint;
                if ((self->pathPoints[0].x != endPoint->x) || (self->pathPoints[0].y != endPoint->y) ||
                    (self->pathPoints[0].z != endPoint->z)) {
                    self->actionFunc = FUN_002d1d1c;
                    FUN_004d66a0(play, &play->colCtx.dyna, self->dyna.bgId);
                    isPosUpdated = false;
                }
            }
        }

        if (isPosUpdated) {
            ObjDanpeilift_UpdatePosition(self, self->curPoint);
        }
    }
}
#endif

void FUN_002d1d1c(ObjDanpeilift* self, PlayState* play) {
    if (!FUN_004ec7dc(&self->dyna)) {
        ObjDanpeilift_UpdatePosition(self, self->curPoint);
        FUN_004e9810(play, &play->colCtx.dyna, self->dyna.bgId);
        self->actionFunc = ObjDanpeilift_Move;
    }
}

#ifdef NON_MATCHING
// 3 words off: for the child's z the game loads the float into r0 and the child into r1, armcc the other way round
// (plain assignments tried: 7 and 9 off).
void FUN_004a9ed0(Actor* thisx, PlayState* play) {
    f32 step;
    ObjDanpeilift* self = (ObjDanpeilift*)thisx;

    self->actionFunc(self, play);
    Actor_SetFocus(&self->dyna.actor, 10.0f);
    if (self->cutsceneTimer > 0) {
        self->cutsceneTimer--;
        if (self->cutsceneTimer == 0) {
            CutsceneManager_Stop(self->dyna.actor.csId);
        }
    }
    if (OBJDANPEILIFT_REACT_TO_PLAYER_ON_TOP(thisx)) {
        f32 target;

        self->isPlayerOnTopPrev = self->isPlayerOnTop;
        self->isPlayerOnTop = FUN_004ec7dc(&self->dyna) ? true : false;
        if ((self->isPlayerOnTop != self->isPlayerOnTopPrev) && (self->maxHeight < 1.0f)) {
            self->cycle = -0x8000;
            self->maxHeight = 6.0f;
        }
        self->cycle += 0xCE4;
        Math_StepToF(&self->maxHeight, 0.0f, 0.12f);
        step = self->isPlayerOnTop ? Math_CosS(fabsf(self->cycleSpeed) * 2048.0f) + 0.02f
                                   : Math_SinS(fabsf(self->cycleSpeed) * 2048.0f) + 0.02f;
        target = self->isPlayerOnTop ? -8.0f : 0.0f;
        Math_StepToF(&self->cycleSpeed, target, step);
        self->dyna.actor.shape.yOffset = ((Math_SinS(self->cycle) * self->maxHeight) + self->cycleSpeed) * 10.0f;
    }
    if ((OBJDANPEILIFT_GET_TYPE(thisx) == 1) && (self->dyna.actor.child != NULL)) {
        if (self->dyna.actor.child->update == NULL) {
            self->dyna.actor.child = NULL;
        } else {
            CopyF32(&self->dyna.actor.child->world.pos.x, &self->dyna.actor.world.pos.x);
            self->dyna.actor.child->world.pos.y =
                self->dyna.actor.world.pos.y + (self->dyna.actor.shape.yOffset * self->dyna.actor.scale.y);
            CopyF32(&self->dyna.actor.child->world.pos.z, &self->dyna.actor.world.pos.z);
        }
    }
}
#endif

#ifdef NON_MATCHING
// armcc swaps r1 and r2 for the PlayState-relative base and the timer.
void ObjDanpeilift_Wait(ObjDanpeilift* self, PlayState* play) {
    self->waitTimer--;
    if (self->waitTimer <= 0) {
        self->actionFunc = ObjDanpeilift_Move;
        self->dyna.actor.speed = 0.0f;
    }
}
#endif

// 0x4CE014, mm's ObjDanpeilift_Draw by the draw slot of the actor's profile (0x68A2C8): draws the model with a
// copy of the actor's matrix.
void FUN_004ce014(Actor* thisx, PlayState* play) {
    ObjDanpeilift* self = (ObjDanpeilift*)thisx;
    Mtx34 mtx(self->dyna.actor.modelMtx);

    if (self->model != NULL) {
        FUN_001fe898(self->model, &mtx);
        FUN_0020a898(self->model, 0);
    }
}
}
