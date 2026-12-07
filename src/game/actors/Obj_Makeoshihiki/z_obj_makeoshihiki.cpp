/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Makeoshihiki/z_obj_makeoshihiki.c.
 * `this` is `self` in C++ as in zeldaret/oot3d. ObjMakeoshihiki_GetChildSpawnPointIndex is static: MM3D inlines it into
 * ObjMakeoshihiki_Init, and ObjMakeoshihiki_SetSwitchFlags into ObjMakeoshihiki_Update. ACTOR_OBJ_OSHIHIKI is MM3D's
 * id. */
#include "game/actors/Obj_Makeoshihiki/z_obj_makeoshihiki.h"

extern "C" {

#ifdef NON_MATCHING
// ObjMakeoshihiki_Init: 12 words off, scheduling only. MM3D copies self to r4 first and computes the play offset in r0;
// this copies play first and computes it in r2.
static s32 ObjMakeoshihiki_GetChildSpawnPointIndex(ObjMakeoshihiki* self, PlayState* play) {
    s32 pad;
    s32 pathIndexOffset1 = Flags_GetSwitch(play, OBJMAKEOSHIHIKI_GET_SWITCH_FLAG_1(&self->actor)) ? 1 : 0;
    s32 pathIndexOffset2 = Flags_GetSwitch(play, OBJMAKEOSHIHIKI_GET_SWITCH_FLAG_2(&self->actor)) ? 2 : 0;

    return pathIndexOffset1 + pathIndexOffset2;
}

void ObjMakeoshihiki_Init(Actor* thisx, PlayState* play) {
    ObjMakeoshihiki* self = (ObjMakeoshihiki*)thisx;
    Vec3s* childPoint;
    Path* path;
    s32 childPointIndex;

    path = &play->setupPathList[OBJMAKEOSHIHIKI_GET_PATH_INDEX(&self->actor)];
    self->pathPoints = (Vec3s*)Lib_SegmentedToVirtual(path->points);
    self->pathCount = path->count;
    childPointIndex = ObjMakeoshihiki_GetChildSpawnPointIndex(self, play);
    childPoint = &self->pathPoints[childPointIndex];
    if (Actor_SpawnAsChild(&play->actorCtx, &self->actor, play, ACTOR_OBJ_OSHIHIKI, childPoint->x, childPoint->y,
                           childPoint->z, 0, 0, 0, 0xFFF1) == NULL) {
        Actor_Kill(&self->actor);
    }
}
#endif
static void ObjMakeoshihiki_SetSwitchFlags(ObjMakeoshihiki* self, PlayState* play, s32 pathIndex) {
    s32 pad;
    s32 pad2;
    s32 switchFlag1;
    s32 switchFlag2;

    switchFlag2 = OBJMAKEOSHIHIKI_GET_SWITCH_FLAG_2(&self->actor);
    switchFlag1 = OBJMAKEOSHIHIKI_GET_SWITCH_FLAG_1(&self->actor);

    if (pathIndex & 2) {
        Flags_SetSwitch(play, switchFlag2);
    } else {
        Flags_UnsetSwitch(play, switchFlag2);
    }

    if (pathIndex & 1) {
        Flags_SetSwitch(play, switchFlag1);
    } else {
        Flags_UnsetSwitch(play, switchFlag1);
    }
}

void ObjMakeoshihiki_Update(Actor* thisx, PlayState* play) {
    ObjMakeoshihiki* self = (ObjMakeoshihiki*)thisx;
    Actor* child;
    s32 loopPathIndex;
    Vec3f pathPointF;

    child = self->actor.child;
    if (child != NULL) {
        if (child->update == NULL) {
            self->actor.child = NULL;
        } else {
            for (loopPathIndex = 0; loopPathIndex < self->pathCount; loopPathIndex++) {
                Math_Vec3s_ToVec3f(&pathPointF, &self->pathPoints[loopPathIndex]);
                if (Math3D_Vec3fDistSq(&self->actor.child->world.pos, &pathPointF) < SQ(0.5f)) {
                    ObjMakeoshihiki_SetSwitchFlags(self, play, loopPathIndex);
                    return;
                }
            }
        }
    }
}
}
