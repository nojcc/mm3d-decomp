/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Lupygamelift/z_obj_lupygamelift.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's edits:
 * ObjLupygamelift_SetupWait's timer is 8 (mm's 5, 30 frames a second). ObjLupygamelift_Init makes a model with
 * func_003B9C2C(thisx, play, 4, 1) before DynaPolyActor_Init, its mesh is FUN_00334434(thisx, play, 0) where mm's
 * is object_raillift_Colheader_0048D0, its shadow is FUN_003f0940 where mm's is ActorShadow_DrawSquare, the Deku
 * Flower is MM3D's actor 0x11B, and the rupee is spawned as the Deku Flower's child (when it spawned), at its
 * position and rotation, where mm spawns it with Actor_Spawn at home.pos with no rotation.
 * ObjLupygamelift_SetupWait and ObjLupygamelift_SetupMove are static because MM3D inlines them.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6).
 */
#include "game/actors/Obj_Lupygamelift/z_obj_lupygamelift.h"

extern "C" {

static void ObjLupygamelift_SetupWait(ObjLupygamelift* self) {
    self->timer = 8;
    self->actionFunc = ObjLupygamelift_Wait;
}

#ifdef NON_MATCHING
// 32 words off, as ObjRaillift_Init: the game loads the Deku Flower spawn's rotations y, x, z and stores them to the
// stack as {x, y} then {z, params}, where this loads x, y, z and stores x then {y, z, params}; the rupee spawn's
// differ the same way. Also Lib_SegmentedToVirtual and the literal pool's order, which the build resolves.
void ObjLupygamelift_Init(Actor* thisx, PlayState* play) {
    s32 pad;
    ObjLupygamelift* self = (ObjLupygamelift*)thisx;
    Path* path;
    s32 params;

    Actor_ProcessInitChain(thisx, sObjLupygameliftInitChain);
    self->dyna.actor.scale.y = 0.15f;
    self->dyna.actor.shape.rot.x = 0;
    self->dyna.actor.world.rot.x = 0;
    self->dyna.actor.shape.rot.z = 0;
    self->dyna.actor.world.rot.z = 0;
    self->timer = 0;
    Actor_UpdateBgCheckInfo(play, thisx, 0.0f, 0.0f, 0.0f, UPDBGCHECKINFO_FLAG_4);
    ActorShape_Init(&thisx->shape, 0.0f, FUN_003f0940, 0.0f);
    self->model = func_003B9C2C(thisx, play, 4, 1);
    DynaPolyActor_Init(&self->dyna, DYNA_TRANSFORM_POS);
    DynaPolyActor_LoadMesh(play, &self->dyna, (CollisionHeader*)FUN_00334434(thisx, play, 0));
    self->targetSpeedXZ = thisx->home.rot.z * 0.1f;
    if (self->targetSpeedXZ < 0.0f) {
        self->targetSpeedXZ = -self->targetSpeedXZ;
    }
    self->dyna.actor.home.rot.x = 0;
    self->dyna.actor.home.rot.y = 0;
    self->dyna.actor.home.rot.z = 0;

    path = &play->setupPathList[OBJLUPYGAMELIFT_GET_PATH_INDEX(thisx)];
    self->pointIndex = OBJLUPYGAMELIFT_GET_START_POINT(thisx);
    self->pointCount = path->count;
    if (self->pointIndex >= self->pointCount) {
        self->pointIndex = 0;
    }
    self->pathPoints = (Vec3s*)Lib_SegmentedToVirtual(path->points);
    Actor_SpawnAsChild(&play->actorCtx, &self->dyna.actor, play, ACTOR_OBJ_ETCETERA_MM3D, self->dyna.actor.world.pos.x,
                       self->dyna.actor.world.pos.y, self->dyna.actor.world.pos.z, self->dyna.actor.shape.rot.x,
                       self->dyna.actor.shape.rot.y, self->dyna.actor.shape.rot.z, 0);
    if (OBJLUPYGAMELIFT_GET_RUPEE_COLOR(thisx) != ENGAMELUPY_TYPE_GREEN) {
        params = ENGAMELUPY_TYPE_BLUE;
    } else {
        params = ENGAMELUPY_TYPE_GREEN;
    }
    if (self->dyna.actor.child != NULL) {
        Actor_SpawnAsChild(&play->actorCtx, self->dyna.actor.child, play, ACTOR_EN_GAMELUPY,
                           self->dyna.actor.child->world.pos.x, self->dyna.actor.child->world.pos.y,
                           self->dyna.actor.child->world.pos.z, self->dyna.actor.child->shape.rot.x,
                           self->dyna.actor.child->shape.rot.y, self->dyna.actor.child->shape.rot.z, params);
    }
    ObjLupygamelift_SetupWait(self);
}
#endif

static void ObjLupygamelift_SetupMove(ObjLupygamelift* self) {
    self->actionFunc = ObjLupygamelift_Move;
    CopyF32(&self->dyna.actor.speed, &self->targetSpeedXZ);
}

void ObjLupygamelift_Wait(ObjLupygamelift* self, PlayState* play) {
    if (self->timer == 0) {
        ObjLupygamelift_SetupMove(self);
    } else {
        self->timer--;
    }
}

// 0x4E5DC4, mm's ObjLupygamelift_Draw by the draw slot of the actor's profile (0x68B634): draws the model with a
// copy of the actor's matrix.
void FUN_004e5dc4(Actor* thisx, PlayState* play) {
    ObjLupygamelift* self = (ObjLupygamelift*)thisx;
    Mtx34 mtx(self->dyna.actor.modelMtx);

    if (self->model != NULL) {
        FUN_001fe898(self->model, &mtx);
        FUN_0020a898(self->model, 0);
    }
}
}
