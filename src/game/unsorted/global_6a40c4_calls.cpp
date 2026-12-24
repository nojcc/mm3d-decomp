/* armcc 5.04 b82 matched TU. */
/* FUN_0019137c and FUN_001ad5c0 (0x19137C, 0x1AD5C0): call the function at +4 and +0 of D_006A40C4 with their
 * argument. Written from the game's code. */
#include "global.h"
#include "unk_6a40c4.h"

extern "C" {

void FUN_0019137c(void* arg) {
    D_006A40C4.unk_4(arg);
}

void FUN_001ad5c0(void* arg) {
    D_006A40C4.unk_0(arg);
}
}
