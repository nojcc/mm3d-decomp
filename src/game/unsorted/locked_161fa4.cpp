/* armcc 5.04 b82 matched TU. */
/* FUN_0013d300 (0x13D300): returns 0xE0A04FF8 when the byte at D_006A3F0D is clear; otherwise calls FUN_00161fa4 inside
 * the critical section at D_007B2D7C and returns 0. Written from the game's code. */
#include "global.h"
#include "grezzo/os_scoped_lock.h"

extern "C" {

extern u8 D_006A3F0D;
extern OsCriticalSection D_007B2D7C;
void FUN_00161fa4(void); // 0x161FA4

s32 FUN_0013d300(void) {
    if (!D_006A3F0D) {
        return 0xE0A04FF8;
    }
    FUN_00192be0(&D_007B2D7C);
    FUN_00161fa4();
    FUN_00192c40(&D_007B2D7C);
    return 0;
}
}
