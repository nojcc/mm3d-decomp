/* armcc 5.04 b82 matched TU. */
/* FUN_0015e814 (0x15E814): stores FUN_001720e8 and FUN_00174264 at +0x104 and +0x108, calls FUN_0015e728, then
 * FUN_00160b9c with +0x358, and sets the byte at +0x13C to 2. Written from the game's code. */
#include "unk_160b9c.h"

extern "C" {

void FUN_001720e8(void); // 0x1720E8
void FUN_00174264(void); // 0x174264
void FUN_0015e728(void); // 0x15E728

void FUN_0015e814(Unk160B9C* self) {
    self->unk_104 = (void*)FUN_001720e8;
    self->unk_108 = (void*)FUN_00174264;
    FUN_0015e728();
    FUN_00160b9c(self, &self->unk_358);
    self->unk_13C = 2;
}
}
