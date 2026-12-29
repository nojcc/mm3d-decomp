/* armcc 5.04 b82 matched TU. */
/* FUN_0017ffd4 (0x17FFD4): applies the animation to every member of the layout's group. Written from the game's
 * code. */
#include "grezzo/class_0063ab30.h"

extern "C" {

void FUN_0017ffd4(UiAnimPlayer* self, UiLayout* layout) {
    s32 i;

    if (layout != NULL && self->anim != NULL) {
        for (i = 0; i < self->anim->itemCount; i++) {
            FUN_00198838(self->anim->items[i], layout, self->frame);
        }
    }
}
}
