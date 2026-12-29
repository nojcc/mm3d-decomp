/* armcc 5.04 b82 matched TU. */
/* FUN_005f3808 (0x5F3808): shows Unk63C258's texts, or hides both. Written from the game's code. */
#include "global.h"
#include "grezzo/class_0063c258.h"
#include "grezzo/ui_layouts.h"

extern "C" {

void FUN_005f3808(Unk63C258* self, s32 visible) {
    if (visible) {
        FUN_005f350c(self, self->unk_170, 0);
    } else {
        UiWidget_SetVisible(&self->texts[0]->place, 0);
        UiWidget_SetVisible(&self->texts[1]->place, 0);
    }
    self->unk_171 = visible;
}
}
