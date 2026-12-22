/* armcc 5.04 b82 matched TU. */
/* FUN_00132c2c (0x132C2C): stores its first argument at +4 and +8 and its second at +0. Written from the game's code.
 */
#include "unk_132c2c.h"

extern "C" {

void FUN_00132c2c(Unk132C2C* self, u32 arg1, u32 arg2) {
    self->unk_4 = arg1;
    self->unk_0 = arg2;
    self->unk_8 = arg1;
}
}
