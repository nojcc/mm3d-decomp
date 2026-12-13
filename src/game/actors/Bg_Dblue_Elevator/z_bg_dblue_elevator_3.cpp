/* NON_MATCHING: see BgDblueElevator_Pause. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Bg_Dblue_Elevator/z_bg_dblue_elevator.c.
 * BgDblueElevator_Pause. Its own file, so the setups in the init unit stay as they are.
 * MM3D's: the wait is 90 frames, and the move setup is the call to BgDblueElevator_SetupMove.
 * The entry pointer is the form the init uses. */
#include "game/actors/Bg_Dblue_Elevator/z_bg_dblue_elevator.h"

extern "C" {

void BgDblueElevator_SetupMove(BgDblueElevator* self); // 0x313DA4

#ifdef NON_MATCHING
// 4 off, same length. The water test, the timer and the tail to the move setup match. The wait
// stores the action through r1 before the timer, where the game stores the timer first and reuses r0.
void BgDblueElevator_Pause(BgDblueElevator* self, PlayState* play) {
    s32 index = BG_DBLUE_ELEVATOR_GET_INDEX(&self->dyna.actor);
    BgDblueElevatorStruct1* entry = &sBgDblueElevatorData.entries[index];
    s32 waterFlow = entry->getWaterFlow(self, play);

    if ((waterFlow == BG_DBLUE_ELEVATOR_WATER_FLOW_STOPPED) ||
        (waterFlow == BG_DBLUE_ELEVATOR_WATER_FLOW_BOTH_DIRECTIONS)) {
        self->activationTimer = 90;
        self->actionFunc = BgDblueElevator_WaitActivation;
    } else {
        self->pauseTimer--;
        if (self->pauseTimer <= 0) {
            BgDblueElevator_SetupMove(self);
        }
    }
}
#endif
}
