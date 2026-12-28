/* armcc 5.04 b82 matched TU. */
/* FUN_00144b40 (0x144B40): calls its slot 1, FUN_00159808 on +8, and sets the word at +0x2480 to -1. The object is
 * FUN_00169074's (include/grezzo/class_0063c7e4.h). Written from the game's code. */
#include "grezzo/class_0063c7e4.h"

extern "C" {

void FUN_00144b40(Unk63C7E4* self) {
    self->vfunc_04();
    FUN_00159808(&self->movie);
    self->unk_2480 = -1;
}
}
