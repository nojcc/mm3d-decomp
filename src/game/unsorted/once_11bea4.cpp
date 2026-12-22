/* armcc 5.04 b82 matched TU. */
/* FUN_0010827c (0x10827C): runs FUN_0011bea4 on D_007B2E14 with its arguments the first time it is called, setting the
 * byte at D_006A4048. Written from the game's code. */
#include "global.h"

extern "C" {

extern u8 D_006A4048;
extern char D_007B2E14;
void FUN_0011bea4(void* self, u32 a, u32 b); // 0x11BEA4

void FUN_0010827c(u32 a, u32 b) {
    if (D_006A4048 == 0) {
        D_006A4048 = 1;
        FUN_0011bea4(&D_007B2E14, a, b);
    }
}
}
