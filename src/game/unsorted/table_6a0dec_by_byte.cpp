/* armcc 5.04 b82 matched TU. */
/* FUN_0016155c (0x16155C): word N of the table at 0x6A0DEC, where N is its second argument's low byte. Written from the
 * game's code. */
#include "global.h"

extern "C" {

extern u32 D_006A0DEC[];

u32 FUN_0016155c(void* arg0, s32 index) {
    return D_006A0DEC[(u8)index];
}
}
