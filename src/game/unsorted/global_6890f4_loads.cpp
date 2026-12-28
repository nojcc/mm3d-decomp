/* armcc 5.04 b82 matched TU. */
/* FUN_004dba28 (0x4DBA28) and FUN_004e47cc (0x4E47CC): the halfwords at +0x4C and +0x4E of D_006890F4, which
 * FUN_004cde68 sets. Written from the game's code. */
#include "global.h"

extern "C" {

u16 FUN_004dba28(void) {
    return D_006890F4.unk_4C;
}

u16 FUN_004e47cc(void) {
    return D_006890F4.unk_4E;
}
}
