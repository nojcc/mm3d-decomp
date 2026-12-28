/* armcc 5.04 b82 matched TU. */
/* FUN_005b2d64 (0x5B2D64), of the Bombers' Notebook's ScheduleScreen (include/z3Dschedule.h): releases the texture of
 * the prompt's map and clears it from the pane "event_map_pane". Written from the game's code. */
#include "global.h"
#include "grezzo/class_0063badc.h"
#include "grezzo/class_0063c814.h"
#include "grezzo/class_0063ceb8.h"

void FUN_005b2d64(ScheduleScreen* self) {
    if (self->unk_050 != NULL) {
        self->unk_050->vfunc_04();
    }
    if (self->promptLayout != NULL) {
        ((Unk63CEB8*)FUN_001b87fc((UiWidget*)UiLayout_FindWidget(self->promptLayout, "event_map_pane")))->texture =
            NULL;
    }
}
