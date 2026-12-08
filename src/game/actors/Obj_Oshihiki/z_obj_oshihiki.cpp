/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Oshihiki/z_obj_oshihiki.c.
 * `this` is `self` in C++ as in zeldaret/oot3d. MM3D's .data block has no sColors (Init sets no colour), D_80918940
 * has 8 entries (mm's 16), and sColCheckPoints comes before sScales and sInitChain (the game's order of the block).
 * ObjOshihiki_RotateXZ, ObjOshihiki_ResetFloors, ObjOshihiki_SetScale, ObjOshihiki_SetFloors and
 * ObjOshihiki_GetHighestFloor are inlined into their callers and are static here.
 * ObjOshihiki_Init (context) finds the actor's object itself (FUN_0048e800) and loads the collision header from it
 * (FUN_0060a6f8) where mm loads gameplay_dangeon_keep's; it hands unk_210 to the MM3D-only FUN_001f4fec in place of
 * mm's Lib_SegmentedToVirtual of the material animation, and sets no texture step or colour.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6).
 * ObjOshihiki_SetupOnActor sets gravity first and zeroes the velocity in one chained assignment, x to z (mm zeroes z, y
 * and x one at a time, then sets gravity); MM3D also inlines it into ObjOshihiki_Init.
 */
#include "game/actors/Obj_Oshihiki/z_obj_oshihiki.h"

extern "C" {

s8 D_80918940[] = { 0, 0, 0, 0, 1, 1, 0, 0 };

// The vertices and center of the bottom face
static Vec3f sColCheckPoints[] = {
    { 29.99f, 1.01f, -29.99f }, { -29.99f, 1.01f, -29.99f }, { -29.99f, 1.01f, 29.99f },
    { 29.99f, 1.01f, 29.99f },  { 0.0f, 1.01f, 0.0f },
};

static f32 sScales[] = { 0.1f, 0.2f, 0.4f, 0.1f, 0.2f, 0.4f };

static InitChainEntry sInitChain[] = {
    ICHAIN_F32(cullingVolumeDistance, 4000, ICHAIN_CONTINUE),
    ICHAIN_F32(cullingVolumeScale, 500, ICHAIN_CONTINUE),
    ICHAIN_F32(cullingVolumeDownward, 500, ICHAIN_STOP),
};

static Vec2f sFaceVtx[] = {
    { -30.0f, 0.0f }, { 30.0f, 0.0f }, { -30.0f, 60.0f }, { 30.0f, 60.0f }, { -30.0f, 20.0f }, { 30.0f, 20.0f },
};

static Vec2f sFaceDirection[] = {
    { 1.0f, 1.0f }, { -1.0f, 1.0f }, { 1.0f, -1.0f }, { -1.0f, -1.0f }, { 1.0f, 3.0f }, { -1.0f, 3.0f },
};

static void ObjOshihiki_RotateXZ(Vec3f* out, Vec3f* in, f32 sn, f32 cs) {
    out->x = (in->z * sn) + (in->x * cs);
    out->y = in->y;
    out->z = (in->z * cs) - (in->x * sn);
}

void ObjOshihiki_SetupOnActor(ObjOshihiki* self, PlayState* play) {
    self->stateFlags |= PUSHBLOCK_SETUP_ON_ACTOR;
    self->dyna.actor.gravity = -1.0f;
    self->dyna.actor.velocity.x = self->dyna.actor.velocity.y = self->dyna.actor.velocity.z = 0.0f;
    self->actionFunc = ObjOshihiki_OnActor;
}

#ifdef NON_MATCHING
static void ObjOshihiki_ResetFloors(ObjOshihiki* self) {
    s32 i;

    for (i = 0; i < ARRAY_COUNT(self->floorBgIds); i++) {
        self->floorBgIds[i] = BGCHECK_SCENE;
    }
}

static void ObjOshihiki_SetScale(ObjOshihiki* self, PlayState* play) {
    Actor_SetScale(&self->dyna.actor, sScales[OBJOSHIHIKI_GET_F(&self->dyna.actor)]);
}

// Context: it references sScales and sInitChain, which place the file's .data. Not compared with the game.
void ObjOshihiki_Init(Actor* thisx, PlayState* play) {
    ObjOshihiki* self = (ObjOshihiki*)thisx;
    void* object = FUN_0048e800(&self->dyna.actor, play);

    DynaPolyActor_Init(&self->dyna, DYNA_TRANSFORM_POS);

    if ((OBJOSHIHIKI_GET_FF00(&self->dyna.actor) >= OBJOSHIHIKI_FF00_0) &&
        (OBJOSHIHIKI_GET_FF00(&self->dyna.actor) < OBJOSHIHIKI_FF00_80)) {
        if (Flags_GetSwitch(play, OBJOSHIHIKI_GET_SWITCH_FLAG(&self->dyna.actor))) {
            switch (OBJOSHIHIKI_GET_F(&self->dyna.actor)) {
                case OBJOSHIHIKI_F_0:
                case OBJOSHIHIKI_F_1:
                case OBJOSHIHIKI_F_2:
                    Actor_Kill(&self->dyna.actor);
                    return;

                default:
                    break;
            }
        } else {
            switch (OBJOSHIHIKI_GET_F(&self->dyna.actor)) {
                case OBJOSHIHIKI_F_3:
                case OBJOSHIHIKI_F_4:
                case OBJOSHIHIKI_F_5:
                    Actor_Kill(&self->dyna.actor);
                    return;

                default:
                    break;
            }
        }
    }

    DynaPolyActor_LoadMesh(play, &self->dyna, FUN_0060a6f8(object, 0));
    ObjOshihiki_SetScale(self, play);
    FUN_001f4fec(&self->dyna.actor, play, &self->unk_210, 15, 0);
    Actor_ProcessInitChain(&self->dyna.actor, sInitChain);
    self->dyna.actor.colChkInfo.mass = MASS_IMMOVABLE;
    ObjOshihiki_ResetFloors(self);
    ObjOshihiki_SetupOnActor(self, play);
}

static void ObjOshihiki_SetFloors(ObjOshihiki* self, PlayState* play) {
    s32 pad;
    Vec3f colCheckPoint;
    Vec3f colCheckOffset;
    s32 i;

    for (i = 0; i < ARRAY_COUNT(sColCheckPoints); i++) {
        colCheckOffset.x = sColCheckPoints[i].x * (self->dyna.actor.scale.x * 10.0f);
        colCheckOffset.y = sColCheckPoints[i].y * (self->dyna.actor.scale.y * 10.0f);
        colCheckOffset.z = sColCheckPoints[i].z * (self->dyna.actor.scale.z * 10.0f);

        ObjOshihiki_RotateXZ(&colCheckPoint, &colCheckOffset, self->yawSin, self->yawCos);

        colCheckPoint.x += self->dyna.actor.world.pos.x;
        colCheckPoint.y += self->dyna.actor.prevPos.y;
        colCheckPoint.z += self->dyna.actor.world.pos.z;

        self->floorHeights[i] = BgCheck_EntityRaycastFloor6(&play->colCtx, &self->floorPolys[i], &self->floorBgIds[i],
                                                            &self->dyna.actor, &colCheckPoint, 0.0f);
    }
}

static s16 ObjOshihiki_GetHighestFloor(ObjOshihiki* self) {
    s32 i;
    s16 highestFloor = 0;

    for (i = 1; i < ARRAY_COUNT(self->floorHeights); i++) {
        if (self->floorHeights[i] > self->floorHeights[highestFloor]) {
            highestFloor = i;
        } else if ((self->floorBgIds[i] == BGCHECK_SCENE) &&
                   ((self->floorHeights[i] - self->floorHeights[highestFloor]) > -0.001f)) {
            highestFloor = i;
        }
    }

    return highestFloor;
}

// 71 words off: the game keeps a second copy of self for the inlined ObjOshihiki_GetHighestFloor and stores the check
// point's y and z one at a time where this stores them as a pair. Context: it references sColCheckPoints.
void ObjOshihiki_SetGround(ObjOshihiki* self, PlayState* play) {
    ObjOshihiki_ResetFloors(self);
    ObjOshihiki_SetFloors(self, play);
    self->highestFloor = ObjOshihiki_GetHighestFloor(self);
    CopyF32(&self->dyna.actor.floorHeight, &self->floorHeights[self->highestFloor]);
}
#endif

s32 ObjOshihiki_CheckWall(PlayState* play, s16 angle, f32 direction, ObjOshihiki* self) {
    f32 maxDists[2];
    f32 maxDist;
    f32 sn;
    f32 cs;
    s32 i;
    Vec3f faceVtx;
    Vec3f faceVtxNext;
    Vec3f posResult;
    Vec3f faceVtxOffset;
    s32 bgId;
    CollisionPoly* outPoly;

    sn = Math_SinS(angle);
    cs = Math_CosS(angle);

    maxDists[0] = ((self->dyna.actor.scale.x * 300.0f) + 60.0f) - 0.5f;
    if (direction > 0.0f) {
        maxDists[1] = maxDists[0];
    } else {
        maxDists[0] = -maxDists[0];
        maxDists[1] = -(((self->dyna.actor.scale.x * 300.0f) + 90.0f) - 0.5f);
    }

    for (i = 0; i < ARRAY_COUNT(sFaceDirection); i++) {
        maxDist = maxDists[D_80918940[i]];

        faceVtxOffset.x = (sFaceVtx[i].x * self->dyna.actor.scale.x * 10.0f) + sFaceDirection[i].x;
        faceVtxOffset.y = (sFaceVtx[i].z * self->dyna.actor.scale.y * 10.0f) + sFaceDirection[i].z;
        faceVtxOffset.z = 0.0f;

        ObjOshihiki_RotateXZ(&faceVtx, &faceVtxOffset, sn, cs);

        faceVtx.x += self->dyna.actor.world.pos.x;
        faceVtx.y += self->dyna.actor.world.pos.y;
        faceVtx.z += self->dyna.actor.world.pos.z;

        faceVtxNext.x = (maxDist * sn) + faceVtx.x;
        faceVtxNext.y = faceVtx.y;
        faceVtxNext.z = (maxDist * cs) + faceVtx.z;

        if (BgCheck_EntityLineTest3(&play->colCtx, &faceVtx, &faceVtxNext, &posResult, &outPoly, true, false, false,
                                    true, &bgId, &self->dyna.actor, 0.0f)) {
            return true;
        }
    }
    return false;
}

void ObjOshihiki_SetupOnScene(ObjOshihiki* self, PlayState* play) {
    self->stateFlags |= PUSHBLOCK_SETUP_ON_SCENE;
    self->dyna.actor.gravity = 0.0f;
    self->dyna.actor.velocity.z = 0.0f;
    self->dyna.actor.velocity.y = 0.0f;
    self->dyna.actor.velocity.x = 0.0f;
    self->actionFunc = ObjOshihiki_OnScene;
}

void ObjOshihiki_Update(Actor* thisx, PlayState* play) {
    ObjOshihiki* self = (ObjOshihiki*)thisx;

    self->stateFlags &=
        ~(PUSHBLOCK_SETUP_FALL | PUSHBLOCK_FALL | PUSHBLOCK_SETUP_PUSH | PUSHBLOCK_PUSH | PUSHBLOCK_SETUP_ON_ACTOR |
          PUSHBLOCK_ON_ACTOR | PUSHBLOCK_SETUP_ON_SCENE | PUSHBLOCK_ON_SCENE);
    self->stateFlags |= PUSHBLOCK_MOVE_UNDER;
    if (self->timer > 0) {
        self->timer--;
    }

    self->dyna.actor.world.rot.y = self->dyna.yRotation;
    self->yawSin = Math_SinS(self->dyna.actor.world.rot.y);
    self->yawCos = Math_CosS(self->dyna.actor.world.rot.y);

    if (self->actionFunc != NULL) {
        self->actionFunc(self, play);
    }
}
}
