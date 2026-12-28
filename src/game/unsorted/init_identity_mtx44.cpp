/* armcc 5.04 b82 matched TU. */
/* FUN_00131770 (0x131770): sets the matrix to Mtx44's identity and returns it. Written from the game's code. */
#include "global.h"

extern "C" {

Mtx44* FUN_00131770(Mtx44* self) {
    FUN_00137e98(self, &Mtx44::Identity());
    return self;
}
}
