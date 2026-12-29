/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Test3/z_en_test3.c.
 * EnTest3_ProcessSchedule_ComputeWaypoint. `this` is `self`. MM3D's:
 *   - on the way to the postman from 15:10, and into the inn after 4:10, the path is a fixed one, and Kafei is put at
 *     its first point if he is more than 10 away from it (0x4B0B30 to 0x4B0C24);
 *   - EnTest3_MoveTowardNextPoint also takes the schedule's output (0x4B0CDC);
 *   - the time gone is a float (0x4B0CA8), and past midnight the difference is taken from 0xFFFF (0x4B0C60 to
 *     0x4B0C68), where mm turns it around and adds 0xFFFF. */
#include "game/actors/En_Test3/z_en_test3.h"

extern "C" {

#ifdef NON_MATCHING
// About 10 words off.
s32 EnTest3_ProcessSchedule_ComputeWaypoint(EnTest3* self, PlayState* play, EnTest3ScheduleResultData* schResultData,
                                            ScheduleOutput* scheduleOutput) {
    u16 now = SCRIPT_TIME_NOW;
    u16 startTime;
    u16 numWaypoints;
    Vec3s* points;
    Vec3f sp0;
    Vec3f sp12;

    if (((scheduleOutput->result == 16) && (CURRENT_TIME >= CLOCK_TIME(15, 10))) ||
        ((scheduleOutput->result == 18) && (CURRENT_TIME > CLOCK_TIME(4, 10)))) {
        switch (scheduleOutput->result) {
            case 16:
                self->currentPath = SubS_GetAdditionalPath(play, 11, 0);
                break;

            case 18:
                self->currentPath = SubS_GetAdditionalPath(play, 42, 0);
                break;

            default:
                break;
        }
        points = (Vec3s*)Lib_SegmentedToVirtual(self->currentPath->points);
        Math_Vec3s_ToVec3f(&sp0, &points[0]);
        Math_Vec3s_ToVec3f(&sp12, &points[1]);
        if (Math_Vec3f_DistXZ(&self->player.actor.world.pos, &sp0) > 10.0f) {
            Math_Vec3f_Copy(&self->player.actor.world.pos, &sp0);
            Math_Vec3f_Copy(&self->player.actor.home.pos, &sp0);
            Math_Vec3f_Copy(&self->player.actor.prevPos, &sp0);
            self->player.actor.shape.rot.y = self->player.yaw = Math_Vec3f_Yaw(&self->player.actor.world.pos, &sp12);
        }
    } else {
        EnTest3_MoveTowardNextPoint(self, play, schResultData, scheduleOutput);
        self->currentPath = SubS_GetAdditionalPath(play, KAFEI_GET_PATH_INDEX(&self->player.actor),
                                                   ABS_ALT(schResultData->pathIndexAndDirection) - 1);
    }

    if ((self->scheduleResult < KAFEI_SCH_INSIDE_SAKONS_HIDEOUT) && (self->scheduleResult != KAFEI_SCH_NONE) &&
        (self->timeSpeed >= 0)) {
        startTime = now;
    } else {
        startTime = scheduleOutput->time0;
    }
    if (scheduleOutput->time1 < startTime) {
        self->schPathRemainingTime = 0xFFFF - (scheduleOutput->time1 - startTime);
    } else {
        self->schPathRemainingTime = scheduleOutput->time1 - startTime;
    }
    self->schPathElapsedTime = now - startTime;
    numWaypoints = startTime = self->currentPath->count - (SUBS_TIME_PATHING_ORDER - 1);
    self->waypointRemainingTime = self->schPathRemainingTime / numWaypoints;
    self->waypointIndex = (s32)(self->schPathElapsedTime / self->waypointRemainingTime) + (SUBS_TIME_PATHING_ORDER - 1);
    self->isTimePathStarted &= ~1;
    self->waypointProgress = 1.0f;
    return true;
}
#endif
}
