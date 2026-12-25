/* armcc 5.04 b82 matched TU. */
/* FUN_0060ad44 (0x60AD44): whether a point is in what a widget or one of its children draws. Written from the game's
 * code; no assert string names the file. */
#include "global.h"
#include "z3Dlayout.h"

extern "C" {

bool FUN_0060ad44(UiWidget* self, s32 arg1, f32 x, f32 y) {
    s32 i;

    if (self->element != NULL && self->element->vfunc_10(self->bounds, arg1, x, y)) {
        return true;
    }
    for (i = 0; i < self->unk_01C; i++) {
        if (FUN_0060ad44(self->children[i], arg1, x, y)) {
            return true;
        }
    }
    return false;
}
}
