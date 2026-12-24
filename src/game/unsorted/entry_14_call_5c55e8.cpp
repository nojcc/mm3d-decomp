/* armcc 5.04 b82 matched TU. */
/* FUN_005c51b0 (0x5C51B0): takes child i, when there is one, out of the widget. Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_005c55e8(UiWidget* self, UiWidget* parent, s32 index); // 0x5C55E8

void FUN_005c51b0(UiWidget* self, s32 i) {
    if (self->children[i] != NULL) {
        FUN_005c55e8(self->children[i], NULL, -1);
    }
}
}
