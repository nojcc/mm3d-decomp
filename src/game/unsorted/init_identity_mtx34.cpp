/* armcc 5.04 b82 matched TU. */
/* FUN_0012f3a0 (0x12F3A0): sets the matrix to Mtx34's identity and returns it. Written from the game's code. */
#include "global.h"

extern "C" {

Mtx34* FUN_0012f3a0(Mtx34* self) {
    FUN_001fe8a0(self, &Mtx34::Identity());
    return self;
}
}
