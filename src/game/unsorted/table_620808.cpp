/* armcc 5.04 b82 matched TU. */
/* FUN_00593e4c (0x593E4C): signed halfword N of the table at 0x620808. Written from the game's code. */
#include "global.h"

extern "C" {

extern s16 D_00620808[];

s16 FUN_00593e4c(s32 index) {
    return D_00620808[index];
}
}
