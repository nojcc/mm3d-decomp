/* armcc 5.04 b82 matched TU. */
/* FUN_0030c4c0 (0x30C4C0): clears the halfword at +0x230, sets the one at +0x11A to 0x5A54 and the function at +0x1F8
 * to FUN_005726d8. Written from the game's code. */
#include "global.h"

typedef struct Unk30C4C0 {
    /* 0x0 */ char unk_0[0x11A];
    /* 0x11A */ s16 unk_11A;
    /* 0x11C */ char unk_11C[0xDC];
    /* 0x1F8 */ void* unk_1F8;
    /* 0x1FC */ char unk_1FC[0x34];
    /* 0x230 */ s16 unk_230;
} Unk30C4C0;

extern "C" {

void FUN_005726d8(void); // 0x5726D8, not read yet

void FUN_0030c4c0(Unk30C4C0* self) {
    self->unk_230 = 0;
    self->unk_11A = 0x5A54;
    self->unk_1F8 = (void*)FUN_005726d8;
}
}
