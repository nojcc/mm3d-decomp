/* armcc 5.04 b82 matched TU. */
/* FUN_00126100 (0x126100): calls FUN_0013470c with the hint movie, the words at +0x1C and +0x20 of FUN_00169074's
 * object, the object and its argument. Written from the game's code. */
#include "grezzo/class_0063c7e4.h"

extern "C" {

void FUN_00126100(Unk63C7E4* self, u32 arg) {
    FUN_0013470c((struct Unk13470C*)&self->movie, (u32)self->unk_001C, self->unk_0020, self, arg);
}
}
