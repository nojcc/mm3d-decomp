/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Dblue_Elevator/z_bg_dblue_elevator.c.
 * Its own unit: z_bg_dblue_elevator_2.cpp has a static BgDblueElevator_SetupMove. The activation wait is 90
 * frames (mm's 60, scaled by 3 / 2). `this` is `self`. */
#include "game/actors/Bg_Dblue_Elevator/z_bg_dblue_elevator.h"

extern "C" {

void BgDblueElevator_SetupMove(BgDblueElevator* self); // 0x313DA4

void BgDblueElevator_WaitActivation(BgDblueElevator* self, PlayState* play) {
    s32 index = BG_DBLUE_ELEVATOR_GET_INDEX(&self->dyna.actor);
    s32 waterFlow = sBgDblueElevatorData.entries[index].getWaterFlow(self, play);

    if ((waterFlow == BG_DBLUE_ELEVATOR_WATER_FLOW_STOPPED) ||
        (waterFlow == BG_DBLUE_ELEVATOR_WATER_FLOW_BOTH_DIRECTIONS)) {
        self->activationTimer = 90;
    } else {
        self->activationTimer--;
        if (self->activationTimer <= 0) {
            BgDblueElevator_SetupMove(self);
        }
    }
}
}
