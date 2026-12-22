/* armcc 5.04 b82 matched TU. */
/* FUN_005fb550 (0x5FB550): calls FUN_005fb3ac, then returns +0x280 of its argument. Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_005fb3ac(u8* self); // 0x5FB3AC

u8* FUN_005fb550(u8* self) {
    FUN_005fb3ac(self);
    return self + 0x280;
}
}
