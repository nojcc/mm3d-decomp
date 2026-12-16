/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Dblue_Elevator/z_bg_dblue_elevator.c.
 * The out-of-line BgDblueElevator_SetupMove that z_bg_dblue_elevator_3.cpp and z_bg_dblue_elevator_4.cpp call, as
 * mm's. `this` is `self`. */
#include "game/actors/Bg_Dblue_Elevator/z_bg_dblue_elevator.h"

extern "C" {

void BgDblueElevator_SetupMove(BgDblueElevator* self) {
    self->actionFunc = BgDblueElevator_Move;
    self->posStep = 0.0f;
}
}
