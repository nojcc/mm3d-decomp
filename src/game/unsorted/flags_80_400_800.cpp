/* armcc 5.04 b82 matched TU. */
/* FUN_005e17c4 (0x5E17C4): stores a word at +0x11C, clears flag 0x80 at +0x1C and sets or clears 0x800 and 0x400 by
 * its last two arguments, in the draw description (Unk79CEC0Desc). Written from the game's code. */
#include "unk_79cec0.h"

extern "C" {

void FUN_005e17c4(Unk79CEC0Desc* self, void* arg1, bool arg2, bool arg3) {
    self->unk_11C = (s32)arg1;
    self->SetFlag(0x80, false);
    self->SetFlag(0x800, arg2);
    self->SetFlag(0x400, arg3);
}
}
