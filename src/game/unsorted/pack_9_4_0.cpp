/* armcc 5.04 b82 matched TU. */
/* FUN_00233274 (0x233274): packs its three arguments into a halfword: the first from bit 9, the second from bit 4, the
 * third below. Written from the game's code. */
#include "global.h"

extern "C" {

u16 FUN_00233274(s32 a, s32 b, s32 c) {
    return (a << 9) | (b << 4) | c;
}
}
