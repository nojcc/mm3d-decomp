/* armcc 5.04 b82 matched TU. */
/* FUN_005b3c90 (0x5B3C90), of the Bombers' Notebook's ScheduleScreen (include/z3Dschedule.h): while the top overlay
 * shows, restarts the animation on unk_77C and stops unk_6AC's; else plays unk_6AC's animation from its start.
 * Written from the game's code. */
#include "global.h"
#include "grezzo/class_0063c814.h"
#include "unk_5f5a84.h"

void FUN_005b3c90(ScheduleScreen* self, UiScreenContext* context, s32 arg2) {
    if (self->topOverlayShown) {
        UiAnimPlayer_Play(self->unk_77C, self->unk_788, 0, 0.0f);
        FUN_0019294c(self->unk_77C);
        FUN_005f6238(self->unk_6AC);
    } else {
        FUN_005f5a84(self->unk_6AC, 0);
    }
}
