/* armcc 5.04 b82 matched TU. */
/* FUN_0015208c (0x15208C): calls FUN_001082e4, then FUN_0015209c. FUN_001082bc (0x1082BC): calls FUN_0011bea4 on
 * D_007C9204 with 0xE000000 and 0x2000000. FUN_001082d0 (0x1082D0): calls FUN_0011bea4 on D_007C16E0 with 0x10000000
 * and 0x4000000. FUN_00108300 (0x108300): calls FUN_00121904, FUN_00121950 and FUN_0012a0e8. Written from the game's
 * code. */
#include "global.h"

extern "C" {

void FUN_001082e4(void); // 0x1082E4
void FUN_0015209c(void); // 0x15209C

void FUN_0015208c(void) {
    FUN_001082e4();
    FUN_0015209c();
}

extern char D_007C9204;
void FUN_0011bea4(void* self, u32 a, u32 b); // 0x11BEA4

void FUN_001082bc(void) {
    FUN_0011bea4(&D_007C9204, 0xE000000, 0x2000000);
}

extern char D_007C16E0;
void FUN_0011bea4(void* self, u32 a, u32 b); // 0x11BEA4

void FUN_001082d0(void) {
    FUN_0011bea4(&D_007C16E0, 0x10000000, 0x4000000);
}

void FUN_00121904(void); // 0x121904
void FUN_00121950(void); // 0x121950
void FUN_0012a0e8(void); // 0x12A0E8

void FUN_00108300(void) {
    FUN_00121904();
    FUN_00121950();
    FUN_0012a0e8();
}
}
