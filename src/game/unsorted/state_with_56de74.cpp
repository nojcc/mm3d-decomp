/* armcc 5.04 b82 matched TU. */
/* FUN_0030bdb8 (0x30BDB8): sets the timers and floats of a state and the function at +0xB68. Written from the game's
 * code. */
#include "unk_30bdb8.h"

extern "C" {

void FUN_0030bdb8(Unk30BDB8* self) {
    self->unk_BF4 = 10.0f;
    self->unk_BF8 = 30.0f;
    self->unk_B8C = 4;
    self->unk_BAC = 0;
    self->actionFunc = FUN_0056de74;
}
}
