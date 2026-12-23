/* armcc 5.04 b82 matched TU. */
/* FUN_001376bc (0x1376BC): calls GX_RequestDma with its four arguments and 1. FUN_001565ac (0x1565AC): calls
 * FUN_00156f98 with its five arguments. FUN_005d0b10 (0x5D0B10): calls FUN_005c700c with its four arguments and 3.
 * Written from the game's code. */
#include "global.h"

extern "C" {

s32 GX_RequestDma(void* a, void* b, void* c, void* d, s32 e); // 0x13ECEC

s32 FUN_001376bc(void* a, void* b, void* c, void* d) {
    return GX_RequestDma(a, b, c, d, 1);
}

s32 FUN_00156f98(void* a, void* b, void* c, void* d, void* e); // 0x156F98

s32 FUN_001565ac(void* a, void* b, void* c, void* d, void* e) {
    return FUN_00156f98(a, b, c, d, e);
}

s32 FUN_005c700c(void* a, void* b, void* c, void* d, s32 e); // 0x5C700C

s32 FUN_005d0b10(void* a, void* b, void* c, void* d) {
    return FUN_005c700c(a, b, c, d, 3);
}
}
