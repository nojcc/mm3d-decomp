/* armcc 5.04 b82 matched TU. */
/* FUN_0012fe4c (0x12FE4C): returns 0 when the byte at +1 of D_006A3DD8 is 0, and otherwise clears it and returns what
 * GSPGPU_RestoreVramSysArea_WithSession returns. Written from the game's code. */
#include "global.h"
#include "sdk/applet.h"

extern "C" {

s32 GSPGPU_RestoreVramSysArea_WithSession(void); // 0x13F164

s32 FUN_0012fe4c(void) {
    if (D_006A3DD8.unk_1 == 0) {
        return 0;
    }
    D_006A3DD8.unk_1 = 0;
    return GSPGPU_RestoreVramSysArea_WithSession();
}
}
