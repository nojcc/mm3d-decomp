/* armcc 5.04 b82 matched TU. */
/* FUN_0014ee28 (0x14EE28): calls FUN_00167c8c on +0xCB1C and FUN_001421c8 on +0xCAC0, then FUN_0014ee5c with 1 and with
 * 0. Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_00167c8c(u8* p);     // 0x167C8C
void FUN_001421c8(u8* p);     // 0x1421C8
void FUN_0014ee5c(s32 value); // 0x14EE5C

void FUN_0014ee28(u8* self) {
    FUN_00167c8c(self + 0xCB1C);
    FUN_001421c8(self + 0xCAC0);
    FUN_0014ee5c(1);
    FUN_0014ee5c(0);
}
}
