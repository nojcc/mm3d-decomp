/* armcc 5.04 b82. NON_MATCHING: see func_80AF8ED4. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Pm/z_en_pm.c.
 * func_80AF8ED4: its caller at 0x315E58 passes mm's EnPm ids in mm's order. MM3D compares the found actor with self
 * (0x260560), where mm compares self with it; EnPm_FindActor is inlined. */
#include "game/actors/En_Pm/z_en_pm.h"

extern "C" {

#ifdef NON_MATCHING
static Actor* EnPm_FindActor(EnPm* self, PlayState* play, u8 actorCategory, s16 actorId) {
    Actor* actorIter = NULL;

    while (true) {
        actorIter = SubS_FindActor(play, actorIter, actorCategory, actorId);

        if (actorIter == NULL) {
            break;
        }

        if ((actorIter != &self->actor) && (actorIter->update != NULL)) {
            break;
        }

        if (actorIter->next == NULL) {
            actorIter = NULL;
            break;
        }

        actorIter = actorIter->next;
    }

    return actorIter;
}

// 21 words off, same size. The game's takes the category as a constant (it is only called with ACTORCAT_NPC), as armcc
// does for a static function with its callers in the same file; that form is 4 words off.
s32 func_80AF8ED4(EnPm* self, PlayState* play, ScheduleOutput* scheduleOutput, u8 actorCategory, s16 actorId) {
    u8 pathIndex = self->actor.params & 0xFF;
    Vec3s* sp48;
    Vec3f sp3C;
    Vec3f sp30;
    Actor* actor;
    s32 ret = false;

    self->timePath = NULL;
    actor = EnPm_FindActor(self, play, actorCategory, actorId);

    if (D_00680AA8[scheduleOutput->result] >= 0) {
        self->timePath = SubS_GetAdditionalPath(play, pathIndex, D_00680AA8[scheduleOutput->result]);
    }

    if ((actor != NULL) && (actor->update != NULL)) {
        if (self->timePath != NULL) {
            sp48 = (Vec3s*)Lib_SegmentedToVirtual(self->timePath->points);
            Math_Vec3s_ToVec3f(&sp3C, &sp48[self->timePath->count - 2]);
            Math_Vec3s_ToVec3f(&sp30, &sp48[self->timePath->count - 1]);
            self->actor.shape.shadowDraw = NULL;
            self->actor.world.rot.y = Math_Vec3f_Yaw(&sp3C, &sp30);
            Math_Vec3f_Copy(&self->actor.world.pos, &sp30);
            ret = true;
        }
    }
    return ret;
}
#endif
}
