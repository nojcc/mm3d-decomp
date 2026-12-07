/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Makeoshihiki/z_obj_makeoshihiki.c.
 * `this` is `self` in C++ as in zeldaret/oot3d. ObjMakeoshihiki_GetChildSpawnPointIndex is static: MM3D inlines it into
 * ObjMakeoshihiki_Init. ACTOR_OBJ_OSHIHIKI is MM3D's id. */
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
}
