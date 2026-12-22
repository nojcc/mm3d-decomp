/* armcc 5.04 b82 matched TU. */
/* FUN_00464950 (0x464950): sets the bits of its argument in the word at +0x10 of D_006890F4. FUN_004a79cc
 * (0x4A79CC): clears the bits of its argument in the word at +0x10 of D_006890F4. Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_00464950(u32 bits) {
    D_006890F4.unk_10 |= bits;
}

void FUN_004a79cc(u32 bits) {
    D_006890F4.unk_10 &= ~bits;
}
}
