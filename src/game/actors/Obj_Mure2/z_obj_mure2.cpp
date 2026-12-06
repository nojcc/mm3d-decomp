/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Mure2/z_obj_mure2.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d.
 * ObjMure2_SpawnChildren, ObjMure2_GetChildParams, ObjMure2_ClearChildrenList, ObjMure2_KillChildren,
 * func_809613B0 and ObjMure2_SetupWaitForPlayerOutOfRange are static: MM3D inlines them.
 * The profile is left out: nothing places it yet.
 * ObjMure2_WaitForPlayerInRange does not match yet (NON_MATCHING): it is the file's context, which keeps
 * sActivationRangesSq, sActorIds and sSpawnPosFuncs in the file's .data at the game's offsets. */
#include "game/actors/Obj_Mure2/z_obj_mure2.h"

extern "C" {

static void ObjMure2_SpawnChildren(ObjMure2* self, PlayState* play);
void func_809613C4(ObjMure2* self, PlayState* play);
void ObjMure2_SetupWaitForPlayerInRange(ObjMure2* self);
void ObjMure2_WaitForPlayerInRange(ObjMure2* self, PlayState* play);
void ObjMure2_WaitForPlayerOutOfRange(ObjMure2* self, PlayState* play);
static void ObjMure2_KillChildren(ObjMure2* self, PlayState* play);
static void func_809613B0(ObjMure2* self);
static void ObjMure2_SetupWaitForPlayerOutOfRange(ObjMure2* self);
static void ObjMure2_GetChildParams(s16* childParams, ObjMure2* self);
static void ObjMure2_ClearChildrenList(ObjMure2* self);

static f32 sActivationRangesSq[OBJMURE2_CHILDTYPE_MAX] = {
    SQ(1600.0f), // OBJMURE2_CHILDTYPE_BUSH_RING
    SQ(1600.0f), // OBJMURE2_CHILDTYPE_BUSH_SCATTERED
    SQ(1600.0f), // OBJMURE2_CHILDTYPE_ROCK_RING
};

static f32 sDeactivationRangesSq[OBJMURE2_CHILDTYPE_MAX] = {
    SQ(1705.0f), // OBJMURE2_CHILDTYPE_BUSH_RING
    SQ(1705.0f), // OBJMURE2_CHILDTYPE_BUSH_SCATTERED
    SQ(1705.0f), // OBJMURE2_CHILDTYPE_ROCK_RING
};

static s16 sChildCounts[OBJMURE2_CHILDTYPE_MAX] = {
    OBJ_MURE2_CHILD_COUNT_BUSH_RING,      // OBJMURE2_CHILDTYPE_BUSH_RING
    OBJ_MURE2_CHILD_COUNT_BUSH_SCATTERED, // OBJMURE2_CHILDTYPE_BUSH_SCATTERED
    OBJ_MURE2_CHILD_COUNT_ROCK_RING,      // OBJMURE2_CHILDTYPE_ROCK_RING
};

static s16 sActorIds[OBJMURE2_CHILDTYPE_MAX] = {
    ACTOR_EN_KUSA, // OBJMURE2_CHILDTYPE_BUSH_RING
    ACTOR_EN_KUSA, // OBJMURE2_CHILDTYPE_BUSH_SCATTERED
    ACTOR_EN_ISHI, // OBJMURE2_CHILDTYPE_ROCK_RING
};

static VecPolarS sScatteredBushSpawnInfo[OBJ_MURE2_CHILD_MAX] = {
    { 40, 0x0666 }, { 40, 0x2CCC }, { 40, 0x5999 },  { 40, -0x799A }, { 20, -0x4000 }, { 80, 0x1333 },
    { 80, 0x4000 }, { 80, 0x6CCC }, { 80, -0x6CCD }, { 80, -0x5334 }, { 80, -0x399A }, { 60, -0x2000 },
};

void ObjMure2_GetBushCircleSpawnPos(Vec3f pos[OBJ_MURE2_CHILD_MAX], ObjMure2* self) {
    s32 i;

    Math_Vec3f_Copy(&pos[0], &self->actor.world.pos);
    for (i = 1; i < sChildCounts[OBJ_MURE2_GET_CHILD_TYPE(&self->actor)]; i++) {
        Math_Vec3f_Copy(&pos[i], &self->actor.world.pos);
        (pos + i)->x += 80.0f * Math_SinS((i - 1) * 0x2000);
        (pos + i)->z += 80.0f * Math_CosS((i - 1) * 0x2000);
    }
}

void ObjMure2_GetBushScatteredPos(Vec3f pos[OBJ_MURE2_CHILD_MAX], ObjMure2* self) {
    s32 i;

    for (i = 0; i < sChildCounts[OBJ_MURE2_GET_CHILD_TYPE(&self->actor)]; i++) {
        Math_Vec3f_Copy(pos + i, &self->actor.world.pos);
        (pos + i)->x += sScatteredBushSpawnInfo[i].distance * Math_CosS(sScatteredBushSpawnInfo[i].angle);
        (pos + i)->z -= sScatteredBushSpawnInfo[i].distance * Math_SinS(sScatteredBushSpawnInfo[i].angle);
    }
}

void ObjMure2_GetRocksSpawnPos(Vec3f pos[OBJ_MURE2_CHILD_MAX], ObjMure2* self) {
    s32 i;

    for (i = 0; i < sChildCounts[OBJ_MURE2_GET_CHILD_TYPE(&self->actor)]; i++) {
        Math_Vec3f_Copy(&pos[i], &self->actor.world.pos);
        (pos + i)->x += 80.0f * Math_SinS(i * 0x2000);
        (pos + i)->z += 80.0f * Math_CosS(i * 0x2000);
    }
}

static void ObjMure2_GetChildParams(s16* childParams, ObjMure2* self) {
    s32 childType = OBJ_MURE2_GET_CHILD_TYPE(&self->actor);
    s32 temp_a2 = OBJ_MURE2_GET_CHILD_UPPER_PARAMS(&self->actor);

    if (childType == OBJMURE2_CHILDTYPE_ROCK_RING) {
        *childParams = temp_a2 << 4;
    } else {
        *childParams = temp_a2 << 8;
    }
}

static ObjMure2SpawnPosFunc sSpawnPosFuncs[OBJMURE2_CHILDTYPE_MAX] = {
    ObjMure2_GetBushCircleSpawnPos, // OBJMURE2_CHILDTYPE_BUSH_RING
    ObjMure2_GetBushScatteredPos,   // OBJMURE2_CHILDTYPE_BUSH_SCATTERED
    ObjMure2_GetRocksSpawnPos,      // OBJMURE2_CHILDTYPE_ROCK_RING
};

static void ObjMure2_SpawnChildren(ObjMure2* self, PlayState* play) {
    Vec3f* pos;
    s32 childType = OBJ_MURE2_GET_CHILD_TYPE(&self->actor);
    Vec3f spawnPos[OBJ_MURE2_CHILD_MAX];
    s16 childParams;
    s32 i;

    sSpawnPosFuncs[childType](spawnPos, self);
    ObjMure2_GetChildParams(&childParams, self);
    for (i = 0; i < sChildCounts[childType]; i++) {
        if (self->actors[i] != NULL) {
            continue;
        }
        if (((self->spawnFlags >> i) & 1) == 0) {
            pos = &spawnPos[i];
            self->actors[i] = Actor_SpawnAsChildAndCutscene(
                &play->actorCtx, play, sActorIds[childType], pos->x, pos->y, pos->z, self->actor.world.rot.x, 0,
                self->actor.world.rot.z, childParams, self->actor.csId, self->actor.halfDaysBits, NULL, 1);
            if (self->actors[i] != NULL) {
                self->actors[i]->room = self->actor.room;
            }
        }
    }
}

static void ObjMure2_KillChildren(ObjMure2* self, PlayState* play) {
    s32 i;

    for (i = 0; i < sChildCounts[OBJ_MURE2_GET_CHILD_TYPE(&self->actor)]; i++) {
        if (((self->spawnFlags >> i) & 1) == 0) {
            if (self->actors[i] != NULL) {
                if (Actor_HasParent(self->actors[i], play)) {
                    self->spawnFlags |= 1 << i;
                } else {
                    Actor_Kill(self->actors[i]);
                }
                self->actors[i] = NULL;
            }
        } else {
            self->actors[i] = NULL;
        }
    }
}

static void ObjMure2_ClearChildrenList(ObjMure2* self) {
    s32 i;

    for (i = 0; i < sChildCounts[OBJ_MURE2_GET_CHILD_TYPE(&self->actor)]; i++) {
        if (self->actors[i] == NULL) {
            continue;
        }
        if ((((self->spawnFlags >> i) & 1) == 0) && (self->actors[i]->update == NULL)) {
            self->spawnFlags |= (1 << i);
            self->actors[i] = NULL;
        }
    }
}

static InitChainEntry sInitChain[] = {
    ICHAIN_F32(cullingVolumeDistance, 100, ICHAIN_CONTINUE),
    ICHAIN_F32(cullingVolumeScale, 2100, ICHAIN_CONTINUE),
    ICHAIN_F32(cullingVolumeDownward, 100, ICHAIN_STOP),
};

void ObjMure2_Init(Actor* thisx, PlayState* play) {
    ObjMure2* self = (ObjMure2*)thisx;

    Actor_ProcessInitChain(&self->actor, sInitChain);
    if (play->csCtx.state != CS_STATE_IDLE) {
        self->actor.cullingVolumeDistance += 1200.0f;
    }
    func_809613B0(self);
}

static void func_809613B0(ObjMure2* self) {
    self->actionFunc = func_809613C4;
}

void func_809613C4(ObjMure2* self, PlayState* play) {
    ObjMure2_SetupWaitForPlayerInRange(self);
}

void ObjMure2_SetupWaitForPlayerInRange(ObjMure2* self) {
    self->actionFunc = ObjMure2_WaitForPlayerInRange;
}

#ifdef NON_MATCHING
// 35 words off: MM3D's spawn call takes the position as a Vec3f by value and one more argument (1), and the
// argument stores schedule differently (stm pairs); every parameter type for the call was tried.
void ObjMure2_WaitForPlayerInRange(ObjMure2* self, PlayState* play) {
    if (Math3D_Dist1DSq(self->actor.projectedPos.x, self->actor.projectedPos.z) <
        sActivationRangesSq[OBJ_MURE2_GET_CHILD_TYPE(&self->actor)] * self->rangeMultiplier) {
        self->actor.flags |= ACTOR_FLAG_UPDATE_CULLING_DISABLED;
        ObjMure2_SpawnChildren(self, play);
        ObjMure2_SetupWaitForPlayerOutOfRange(self);
    }
}
#endif

static void ObjMure2_SetupWaitForPlayerOutOfRange(ObjMure2* self) {
    self->actionFunc = ObjMure2_WaitForPlayerOutOfRange;
}

void ObjMure2_WaitForPlayerOutOfRange(ObjMure2* self, PlayState* play) {
    ObjMure2_ClearChildrenList(self);

    if ((sDeactivationRangesSq[OBJ_MURE2_GET_CHILD_TYPE(&self->actor)] * self->rangeMultiplier) <=
        Math3D_Dist1DSq(self->actor.projectedPos.x, self->actor.projectedPos.z)) {
        self->actor.flags &= ~ACTOR_FLAG_UPDATE_CULLING_DISABLED;
        ObjMure2_KillChildren(self, play);
        ObjMure2_SetupWaitForPlayerInRange(self);
    }
}

void ObjMure2_Update(Actor* thisx, PlayState* play) {
    ObjMure2* self = (ObjMure2*)thisx;

    if (play->csCtx.state == CS_STATE_IDLE) {
        self->rangeMultiplier = 1.0f;
    } else {
        self->rangeMultiplier = 4.0f;
    }
    self->actionFunc(self, play);
}
}
