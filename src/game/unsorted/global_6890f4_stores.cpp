/* armcc 5.04 b82 matched TU. */
/* FUN_00486e2c (0x486E2C): stores its third argument in the word at +8 of D_006890F4 and its second in the halfword
 * at +0xE. FUN_004cde68 (0x4CDE68): stores its two arguments in the halfwords at +0x4C and +0x4E of D_006890F4.
 * Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_00486e2c(void* arg0, s16 arg1, u32 arg2) {
    D_006890F4.unk_08 = arg2;
    D_006890F4.unk_0E = arg1;
}

void FUN_004cde68(s16 arg0, s16 arg1) {
    D_006890F4.unk_4C = arg0;
    D_006890F4.unk_4E = arg1;
}
}
