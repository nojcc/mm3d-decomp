/* armcc 5.04 b82 matched TU. */
/* FUN_00123770, FUN_00123838 and FUN_005d0398 (0x123770, 0x123838, 0x5D0398): each stores its two arguments in a
 * word of D_006A3E14 and the word 0x40 after it (+0x2C, +0x20 and +0x14). Written from the game's code. */
#include "global.h"
#include "unk_6a3e14.h"

extern "C" {

void FUN_00123770(Unk6A3E14Func func, void* arg) {
    D_006A3E14.funcs[8] = func;
    D_006A3E14.args[8] = arg;
}

void FUN_00123838(Unk6A3E14Func func, void* arg) {
    D_006A3E14.funcs[5] = func;
    D_006A3E14.args[5] = arg;
}

void FUN_005d0398(Unk6A3E14Func func, void* arg) {
    D_006A3E14.funcs[2] = func;
    D_006A3E14.args[2] = arg;
}
}
