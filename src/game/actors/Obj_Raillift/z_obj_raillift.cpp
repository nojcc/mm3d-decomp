/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Raillift/z_obj_raillift.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's edits:
 * ObjRaillift_Init's mesh is FUN_00334434(actor, play, 0) where mm's is sColHeaders[type]; a Deku Flower platform
 * also makes its model with func_003B9C2C (4 for the colorful platform, 0 otherwise) and any other platform clears
 * it; the Deku Flower spawned is MM3D's actor 0x11B; and a Deku Flower platform with no switch to wait for starts in
 * FUN_00311314 where mm's starts in ObjRaillift_Move. ObjRaillift_StartCutscene's cutscene timer is 75 (mm's 50,
 * 30 frames a second), and CutsceneManager_Queue and CutsceneManager_IsNext take MM3D's extra argument. FUN_004ec7dc
 * and FUN_004e9810 are mm's DynaPolyActor_IsPlayerOnTop and DynaPoly_EnableCollision; ObjRaillift_UpdatePosition is
 * static: MM3D inlines it. ObjRaillift_Init takes play as play2, with mm's usual alias where mm's own has `s32 pad;`:
 * play2 goes to every call that takes play whole.
 * FUN_00467230 is mm's ObjRaillift_Destroy by the destroy slot of the actor's profile (0x68BBD8); MM3D's also frees
 * the model. */
#include "game/actors/Obj_Raillift/z_obj_raillift.h"

extern "C" {

static void ObjRaillift_UpdatePosition(ObjRaillift* self, s32 index) {
    Math_Vec3s_ToVec3f(&self->dyna.actor.world.pos, &self->pathPoints[index]);
}

void FUN_002d1ccc(ObjRaillift* self, PlayState* play) {
    if (!FUN_004ec7dc(&self->dyna)) {
        ObjRaillift_UpdatePosition(self, self->curPoint);
        FUN_004e9810(play, &play->colCtx.dyna, self->dyna.bgId);
        self->actionFunc = ObjRaillift_Move;
    }
}

void ObjRaillift_Init(Actor* thisx, PlayState* play2) {
    ObjRaillift* self = (ObjRaillift*)thisx;
    PlayState* play = play2;
    Path* path;
    s32 type = OBJRAILLIFT_GET_TYPE(thisx);
    s32 isColorful = false;

    Actor_ProcessInitChain(thisx, sObjRailliftInitChain);

    thisx->shape.rot.x = 0;
    thisx->world.rot.x = 0;
    thisx->shape.rot.z = 0;
    thisx->world.rot.z = 0;
    DynaPolyActor_Init(&self->dyna, DYNA_TRANSFORM_POS);
    DynaPolyActor_LoadMesh(play2, &self->dyna, (CollisionHeader*)FUN_00334434(thisx, play2, 0));
    self->speed = OBJRAILLIFT_GET_SPEED(thisx);
    if (self->speed < 0.0f) {
        self->speed = -self->speed;
        isColorful = true;
    }
    if (type == DEKU_FLOWER_PLATFORM) {
        Actor_SpawnAsChild(&play->actorCtx, thisx, play2, ACTOR_OBJ_ETCETERA_MM3D, thisx->world.pos.x,
                           thisx->world.pos.y, thisx->world.pos.z, thisx->shape.rot.x, thisx->shape.rot.y,
                           thisx->shape.rot.z, DEKU_FLOWER_PARAMS(DEKU_FLOWER_TYPE_PINK));
        if (isColorful) {
            thisx->draw = FUN_004bf1ec;
            self->model = func_003B9C2C(thisx, play2, 4, 1);
        } else {
            thisx->draw = FUN_004bf1ac;
            self->model = func_003B9C2C(thisx, play2, 0, 1);
        }
    } else {
        self->model = NULL;
    }
    if (self->speed < 0.01f) {
        self->actionFunc = ObjRaillift_DoNothing;
    } else {
        path = &play->setupPathList[OBJRAILLIFT_GET_PATH_INDEX(thisx)];
        self->curPoint = OBJRAILLIFT_GET_STARTING_POINT(thisx);
        self->endPoint = path->count - 1;
        self->direction = 1;
        self->pathPoints = (Vec3s*)Lib_SegmentedToVirtual(path->points);
        ObjRaillift_UpdatePosition(self, self->curPoint);
        if (OBJRAILLIFT_HAS_FLAG(thisx) && !Flags_GetSwitch(play2, OBJRAILLIFT_GET_SWITCH_FLAG(thisx))) {
            self->actionFunc = ObjRaillift_Idle;
        } else if (OBJRAILLIFT_GET_TYPE(thisx) != DEKU_FLOWER_PLATFORM) {
            self->actionFunc = ObjRaillift_Move;
        } else {
            self->actionFunc = FUN_00311314;
        }
    }
}

void ObjRaillift_Idle(ObjRaillift* self, PlayState* play) {
    if (Flags_GetSwitch(play, OBJRAILLIFT_GET_SWITCH_FLAG(&self->dyna.actor))) {
        self->dyna.actor.speed = 0.0f;
        CutsceneManager_Queue(self->dyna.actor.csId, 1);
        self->actionFunc = ObjRaillift_StartCutscene;
    }
}

void ObjRaillift_StartCutscene(ObjRaillift* self, PlayState* play) {
    if (CutsceneManager_IsNext(self->dyna.actor.csId, 0)) {
        CutsceneManager_StartWithPlayerCs(self->dyna.actor.csId, &self->dyna.actor);
        self->cutsceneTimer = 75;
        self->actionFunc = ObjRaillift_Move;
    } else {
        CutsceneManager_Queue(self->dyna.actor.csId, 1);
    }
}

// 0x4A9E90, mm's ObjRaillift_Draw by the draw slot of the actor's profile (0x68BBD8): draws the model with a
// copy of the actor's matrix.
void FUN_004a9e90(Actor* thisx, PlayState* play) {
    ObjRaillift* self = (ObjRaillift*)thisx;
    Mtx34 mtx(self->dyna.actor.modelMtx);

    if (self->model != NULL) {
        FUN_001fe898(self->model, &mtx);
        FUN_0020a898(self->model, 0);
    }
}

// 0x4BF1AC, mm's ObjRaillift_DrawDekuFlowerPlatform (ObjRaillift_Init sets it).
void FUN_004bf1ac(Actor* thisx, PlayState* play) {
    ObjRaillift* self = (ObjRaillift*)thisx;
    Mtx34 mtx(self->dyna.actor.modelMtx);

    if (self->model != NULL) {
        FUN_001fe898(self->model, &mtx);
        FUN_0020a898(self->model, 0);
    }
}

// 0x4BF1EC, mm's ObjRaillift_DrawDekuFlowerPlatformColorful (ObjRaillift_Init sets it).
void FUN_004bf1ec(Actor* thisx, PlayState* play) {
    ObjRaillift* self = (ObjRaillift*)thisx;
    Mtx34 mtx(self->dyna.actor.modelMtx);

    if (self->model != NULL) {
        FUN_001fe898(self->model, &mtx);
        FUN_0020a898(self->model, 0);
    }
}

void FUN_00467230(Actor* thisx, PlayState* play) {
    ObjRaillift* self = (ObjRaillift*)thisx;

    DynaPoly_DeleteBgActor(play, &play->colCtx.dyna, self->dyna.bgId);
    func_0048E654(&self->model);
}
}
