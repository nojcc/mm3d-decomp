/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Ig/z_en_ig.c.
 * func_80BF1C44 in its own unit: defining it in z_en_ig.cpp reschedules the functions already matched there.
 * EnIg_FindActor is inlined, and it searches ACTORCAT_NPC rather than the category argument. */
#include "game/actors/En_Ig/z_en_ig.h"

extern s32 D_80BF3318[]; // 0x66F4BC

extern "C" {

#ifdef NON_MATCHING
// 34 words off, same size. SubS_FindActor's s16 actor id is sign-extended and the path byte is masked again, so
// play, the id and the path land in different registers from the game's. The search loop and the path points match.
s32 func_80BF1C44(EnIg* self, PlayState* play, ScheduleOutput* scheduleOutput, s32 actorCategory, s32 actorId) {
    u8 pathIndex = ENIG_GET_PATH_INDEX(&self->actor);
    Vec3s* points;
    Vec3f point;
    Vec3f endPoint;
    Actor* found = NULL;
    s32 reached = false;

    while (true) {
        found = SubS_FindActor(play, found, ACTORCAT_NPC, actorId);

        if (found == NULL) {
            break;
        }

        if (((EnIg*)found != self) && (found->update != NULL)) {
            break;
        }

        if (found->next == NULL) {
            found = NULL;
            break;
        }
        found = found->next;
    }

    self->timePath = NULL;

    if (D_80BF3318[scheduleOutput->result] >= 0) {
        self->timePath = SubS_GetAdditionalPath(play, pathIndex, D_80BF3318[scheduleOutput->result]);
    }

    if ((found != NULL) && (found->update != NULL) && (self->timePath != NULL)) {
        points = (Vec3s*)Lib_SegmentedToVirtual(self->timePath->points);
        Math_Vec3s_ToVec3f(&point, &points[self->timePath->count - 2]);
        Math_Vec3s_ToVec3f(&endPoint, &points[self->timePath->count - 1]);
        self->actor.shape.shadowDraw = NULL;
        self->actor.world.rot.y = Math_Vec3f_Yaw(&point, &endPoint);
        Math_Vec3f_Copy(&self->actor.world.pos, &endPoint);
        reached = true;
    }
    return reached;
}
#endif
}
