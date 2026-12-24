/* armcc 5.04 b82 matched TU. */
/* FUN_001c164c (0x1C164C): hands its argument to FUN_001934a4, then FUN_001c1664 with the result and the argument.
 * Written from the game's code. */
#include "unk_1934a4.h"

extern "C" {

void FUN_001c1664(void* a, void* b); // 0x1C1664

void FUN_001c164c(void* arg) {
    FUN_001c1664(FUN_001934a4(arg), arg);
}
}
