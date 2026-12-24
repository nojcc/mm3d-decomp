/* armcc 5.04 b82 matched TU. */
/* FUN_00108a54 (0x108A54): calls the functions at +0x40 and +0x44 of D_006A3E14, when they are set, with the words at
 * +0x80 and +0x84. Written from the game's code. */
#include "global.h"
#include "unk_6a3e14.h"

extern "C" {

void FUN_00108a54(void) {
    if (D_006A3E14.funcs[13] != NULL) {
        D_006A3E14.funcs[13](D_006A3E14.args[13]);
    }
    if (D_006A3E14.funcs[14] != NULL) {
        D_006A3E14.funcs[14](D_006A3E14.args[14]);
    }
}
}
