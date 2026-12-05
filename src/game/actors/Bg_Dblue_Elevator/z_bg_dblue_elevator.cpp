/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Dblue_Elevator/z_bg_dblue_elevator.c.
 * Function body unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d. */
#include "game/actors/Bg_Dblue_Elevator/z_bg_dblue_elevator.h"

extern "C" {

s32 BgDblueElevator_GetWaterFlowFromCeiling(BgDblueElevator* self, PlayState* play) {
    Actor* thisx = &self->dyna.actor;

    if (Flags_GetSwitch(play, BG_DBLUE_ELEVATOR_GET_SWITCH_FLAG(thisx, 0))) {
        return BG_DBLUE_ELEVATOR_WATER_FLOW_STOPPED;
    }
    return BG_DBLUE_ELEVATOR_WATER_FLOW_FORWARD;
}
}
