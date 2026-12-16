/* armcc 5.04 b82 matched TU. */
/* The Masks screen (an ItemScreen, include/z3Dui.h; vtable 0x639F94). No assert string names the file, so the name is
 * a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "global.h"
#include "grezzo/class_0063a0dc.h"

void FUN_0059f27c(ItemScreen* self, UiScreenContext* context) {
    f32 step = context->owner->step;
    u32 i;

    FUN_005c0a7c(self, context);
    UiLayout_Calc(self->page, step);
    if (self->state != 1 && self->state != 11) {
        for (i = 0; i < 24; i++) {
            UiLayout_Calc(self->cells[i], step);
        }
    }
}

s32 FUN_0059f904(ItemScreen* self, UiScreenContext* context) {
    return FUN_005c2620(self, context) && !self->unk_CC->playing;
}
