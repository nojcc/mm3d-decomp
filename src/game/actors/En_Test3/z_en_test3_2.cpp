/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Test3/z_en_test3.c.
 * EnTest3_ProcessSchedule_BellRung, in its own unit so the statics of z_en_test3.cpp stay inlined.
 * `this` is `self`. The bell timer is 180 (mm's 120, scaled for 30 frames a second). */
#include "game/actors/En_Test3/z_en_test3.h"

extern "C" {

s32 EnTest3_ProcessSchedule_BellRung(EnTest3* self, PlayState* play, EnTest3ScheduleResultData* schResultData,
                                     ScheduleOutput* scheduleOutput) {
    scheduleOutput->time0 = (u16)SCRIPT_TIME_NOW;
    scheduleOutput->time1 = (u16)(scheduleOutput->time0 + 70);
    EnTest3_ProcessSchedule_ComputeWaypoint(self, play, schResultData, scheduleOutput);
    if (self->player.actor.xzDistToPlayer < 300.0f) {
        self->bellTimer = -1;
    } else {
        self->bellTimer = 120 * 3 / 2;
    }
    return true;
}
}
