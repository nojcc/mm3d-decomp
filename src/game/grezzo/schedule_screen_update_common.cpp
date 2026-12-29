/* armcc 5.04 b82 NON_MATCHING. */
/* ScheduleScreen_UpdateCommon (0x5AB0FC): shows the prompt's map once its file is read, and moves its layout on.
 * Written from the game's code. */
#include "z3Dschedule.h"
#include "global.h"
#include "grezzo/class_00639d78.h"
#include "grezzo/class_0063badc.h"
#include "grezzo/class_0063ceb8.h"
#include "grezzo/class_0063a0dc.h"
#include "grezzo/class_0063c814.h"

extern "C" {

#ifdef NON_MATCHING
// About 20 words off: the registers of the screen and of its layout.
void ScheduleScreen_UpdateCommon(ScheduleScreen* self, UiScreenContext* context) {
    f32 step = context->owner->step;

    if (self->unk_008 != NULL) {
        if (!FUN_001cdb04(self->unk_008)) {
            return;
        }
        if (self->prompt != SCHEDULE_PROMPT_NONE) {
            self->unk_050->vfunc_00(self->unk_008->GetData());
            ((Unk63CEB8*)FUN_001b87fc((UiWidget*)UiLayout_FindWidget(self->promptLayout, "event_map_pane")))->texture =
                self->unk_050;
            if (!self->promptState->playing) {
                UiAnimPlayer_Play(self->promptState, self->unk_05C[0], 0, 0.0f);
            }
        }
        FUN_0012b214(self->unk_008);
        FUN_001de154(self->unk_008);
        self->unk_008 = NULL;
    }
    if (self->promptState->anim == self->unk_05C[0] && !self->promptState->playing) {
        UiAnimPlayer_Play(self->promptState, self->unk_05C[2], 1, 0.0f);
    }
    UiLayout_Calc(self->promptLayout, step);
}
#endif
}
