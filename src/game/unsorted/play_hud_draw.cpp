/* armcc 5.04 b82 matched TU. */
/* PlayHud_Draw (0x19531C): draws the event timer's layout (FUN_001b6c40), then the HUD's, and the countdown's and
 * Perfect's at the HUD's opacity.
 * Written from the game's code: no zeldaret counterpart. */
#include "z3Dlayout.h"
#include "grezzo/class_0063c814.h"
#include "grezzo/class_0063a0dc.h"

extern "C" {

void PlayHud_Draw(PlayHud* self, PlayState* play) {
    if (self->eventTimerLayout != NULL) {
        FUN_001b6c40(self->eventTimerLayout, play);
    }
    if (self->opacity > 0.0f) {
        LayoutDrawManager_Draw(LayoutDrawManager_Get(), &self->layout, 2, 10);
        if (self->countdownLayout != NULL) {
            FUN_00191df4(&self->countdownLayout->root.place, self->opacity);
            LayoutDrawManager_Draw(LayoutDrawManager_Get(), self->countdownLayout, 2, 10);
        }
        if (self->perfectLayout != NULL) {
            FUN_00191df4(&self->perfectLayout->root.place, self->opacity);
            LayoutDrawManager_Draw(LayoutDrawManager_Get(), self->perfectLayout, 2, 10);
        }
    }
}
}
