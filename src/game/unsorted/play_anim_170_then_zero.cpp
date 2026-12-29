/* armcc 5.04 b82 matched TU. */
/* FUN_005f5798 (0x5F5798): plays the first animation of a layout of the class at 0x63C38C and clears unk_180. Written
 * from the game's code. */
#include "grezzo/class_0063c38c.h"

extern "C" {

void FUN_005f5798(Unk63C38C* self) {
    UiAnimPlayer_Play(self->player, self->anims[0], 0, 0.0f);
    self->unk_180 = 0;
}
}
