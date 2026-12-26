/* armcc 5.04 b82 matched TU. */
/* FUN_005a1674 (0x5A1674): places a screen's first cursor. FUN_005a1a54 (0x5A1A54): places its second. Each sets the
 * place of the cursor's layout when it changes, with its dirty and zero bits. Written from the game's code. */
#include "grezzo/class_0063a0dc.h"
#include "z3Dlayout.h"

extern "C" {

void FUN_005a1674(Unk63A0DC* self, Vec3f* pos) {
    UiWidgetPlace_SetTranslate(&self->cursors[0]->root.place, pos);
}

void FUN_005a1a54(Unk63A0DC* self, Vec3f* pos) {
    UiWidgetPlace_SetTranslate(&self->cursors[1]->root.place, pos);
}
}
