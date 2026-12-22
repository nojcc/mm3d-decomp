/* armcc 5.04 b82 matched TU. */
/* FUN_001c119c (0x1C119C): calls FUN_001cac24 with the five words at +0x14 of D_007C0F78, then sets the byte at +3 of
 * D_006B0840 to 5. Written from the game's code. */
#include "global.h"

typedef struct Unk1C119CGlobal {
    /* 0x0 */ char unk_0[0x14];
    /* 0x14 */ u32 unk_14[5];
} Unk1C119CGlobal;

typedef struct Unk1C119CState {
    /* 0x0 */ char unk_0[0x3];
    /* 0x3 */ u8 unk_3;
} Unk1C119CState;

extern "C" {

extern Unk1C119CGlobal D_007C0F78;
extern Unk1C119CState D_006B0840;
void FUN_001cac24(u32 a, u32 b, u32 c, u32 d, u32 e); // 0x1CAC24

void FUN_001c119c(void) {
    FUN_001cac24(D_007C0F78.unk_14[0], D_007C0F78.unk_14[1], D_007C0F78.unk_14[2], D_007C0F78.unk_14[3],
                 D_007C0F78.unk_14[4]);
    D_006B0840.unk_3 = 5;
}
}
