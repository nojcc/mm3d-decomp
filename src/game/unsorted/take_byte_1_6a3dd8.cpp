/* armcc 5.04 b82 matched TU. */
/* FUN_0012fe4c (0x12FE4C): returns 0 when the byte at +1 of D_006A3DD8 is 0, and otherwise clears it and returns what
 * GSPGPU_RestoreVramSysArea_WithSession returns. Written from the game's code. */
#include "global.h"

typedef struct Unk12FE4C {
    /* 0x0 */ char unk_0[0x1];
    /* 0x1 */ u8 unk_1;
} Unk12FE4C;

extern "C" {

extern Unk12FE4C D_006A3DD8;
s32 GSPGPU_RestoreVramSysArea_WithSession(void); // 0x13F164

s32 FUN_0012fe4c(void) {
    if (D_006A3DD8.unk_1 == 0) {
        return 0;
    }
    D_006A3DD8.unk_1 = 0;
    return GSPGPU_RestoreVramSysArea_WithSession();
}
}
