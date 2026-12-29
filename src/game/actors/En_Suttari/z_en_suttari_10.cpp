/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Suttari/z_en_suttari.c.
 * func_80BABF64, with func_80BABC48 and func_80BABDD8 inlined. `this` is `self`. MM3D's: the time gone is a float
 * (0x419DE4), past midnight the difference is taken from 0xFFFF (0x419DC8 to 0x419DD0) where mm turns it around and
 * adds 0xFFFF, unk42C and unk430 are cleared after the waypoint (0x419E28), and CopyVec3f copies the position where the
 * game does so through core registers (0x419F48). The unused pad is mm's (line 718). */
#include "game/actors/En_Suttari/z_en_suttari.h"
#include "copy_vec3f.h"

extern "C" {

#ifdef NON_MATCHING
// About 43 words off.
static s32 func_80BABC48(EnSuttari* self, PlayState* play, ScheduleOutput* scheduleOutput) {
    u16 sp26 = SCRIPT_TIME_NOW;
    u16 phi_a0;
    u8 pathIndex = ENSUTTARI_GET_PATH_INDEX(&self->actor);
    u16 tmp;

    if (D_00684208[scheduleOutput->result] >= 0) {
        self->timePath = SubS_GetAdditionalPath(play, pathIndex, D_00684208[scheduleOutput->result]);
    }
    if (self->timePath == NULL) {
        return 0;
    }
    if ((self->scheduleResult != 0) && (self->scheduleResult < 0xC) && (self->timePathTimeSpeed >= 0)) {
        phi_a0 = sp26;
    } else {
        phi_a0 = scheduleOutput->time0;
    }
    if (scheduleOutput->time1 < phi_a0) {
        self->timePathTotalTime = 0xFFFF - (scheduleOutput->time1 - phi_a0);
    } else {
        self->timePathTotalTime = scheduleOutput->time1 - phi_a0;
    }
    self->timePathElapsedTime = sp26 - phi_a0;
    tmp = phi_a0 = self->timePath->count - (SUBS_TIME_PATHING_ORDER - 1);
    self->timePathWaypointTime = self->timePathTotalTime / tmp;
    self->timePathWaypoint =
        (s32)(self->timePathElapsedTime / self->timePathWaypointTime) + (SUBS_TIME_PATHING_ORDER - 1);
    self->unk42C = 0;
    self->unk430 = 0;
    return 1;
}

static s32 func_80BABDD8(EnSuttari* self, PlayState* play, ScheduleOutput* scheduleOutput) {
    s32 pad;
    EnDoor* door;
    u8 pathIndex = ENSUTTARI_GET_PATH_INDEX(&self->actor);
    u16 sp44 = SCRIPT_TIME_NOW;
    Vec3f sp38;
    Vec3f sp2C;
    Vec3s* sp28;
    s32 sp24;

    if ((self->scheduleResult == 10) || (self->scheduleResult == 11) || (self->scheduleResult == 2)) {
        return false;
    }
    door = (EnDoor*)SubS_FindNearestActor(&self->actor, play, ACTORCAT_DOOR, ACTOR_EN_DOOR);
    sp24 = D_00684208[scheduleOutput->result];
    if ((door != NULL) && (sp24 >= 0)) {
        self->timePath = SubS_GetAdditionalPath(play, pathIndex, sp24);
    }
    if ((door == NULL) || (self->timePath == NULL)) {
        return false;
    }
    sp28 = (Vec3s*)Lib_SegmentedToVirtual(self->timePath->points);
    Math_Vec3s_ToVec3f(&sp38, &sp28[0]);
    Math_Vec3s_ToVec3f(&sp2C, &sp28[1]);
    self->unk434 = sp44 - scheduleOutput->time0;
    self->unk436 = scheduleOutput->time1 - scheduleOutput->time0;
    if ((scheduleOutput->result != 10) && (scheduleOutput->result != 11)) {
        door->openTimer = 75;
    }
    Math_Vec3f_Copy(&self->unk438, &sp38);
    Math_Vec3f_Copy(&self->unk444, &sp2C);
    self->actor.world.rot.y = Math_Vec3f_Yaw(&sp38, &sp2C);
    CopyVec3f(&self->actor.world.pos, &sp38);
    return true;
}

s32 func_80BABF64(EnSuttari* self, PlayState* play, ScheduleOutput* scheduleOutput) {
    s32 ret;

    switch (scheduleOutput->result) {
        case 15:
        case 14:
        case 13:
        case 12:
            ret = func_80BABC48(self, play, scheduleOutput);
            break;

        case 11:
        case 10:
        case 9:
        case 8:
        case 7:
        case 6:
            ret = func_80BABDD8(self, play, scheduleOutput);
            break;

        case 5:
        case 4:
        case 3:
        case 2:
        case 1:
            ret = true;
            break;

        default:
            ret = false;
            break;
    }
    return ret;
}
#endif
}
