/* armcc 5.04 b82 matched TU. */
/* FUN_005c0a7c (0x5C0A7C): steps its layouts. Written from the game's code. */
#include "global.h"
#include "grezzo/class_0063a0dc.h"

extern "C" {

void FUN_005c0a7c(ItemScreen* self, UiScreenContext* context) {
    FUN_005a1358(self, context);
    f32 step = context->owner->step;
    UiLayout_Calc(self->titleBar, step);
    UiLayout_Calc(self->topDim, step);
    if (self->state != 1 && self->state != 11) {
        for (u32 i = 0; i < 4; i++) {
            UiLayout_Calc(self->buttonIcons[i], step);
        }
    }
    UiLayout_Calc(self->unk_68, step);
    UiLayout_Calc(*(UiLayout**)self->unk_6C, step);
    if (self->unk_9E != 0) {
        UiLayout_Calc(self->unk_70, step);
    }
}
}
