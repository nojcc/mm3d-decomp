/* armcc 5.04 b82 matched TU. */
/* FUN_00136624 (0x136624): stores 0x1C00 through its argument, sets bit 16 and bit 12 and clears bit 13 of the word at
 * +0x770 of D_006A44E4, then hands it to FUN_00146e3c. Written from the game's code. */
#include "global.h"

typedef struct Unk136624 {
    /* 0x000 */ char unk_000[0x770];
    /* 0x770 */ u32 unk_770;
} Unk136624;

extern "C" {

extern Unk136624* D_006A44E4;
void FUN_00146e3c(u32 value); // 0x146E3C

void FUN_00136624(u32* out) {
    Unk136624* p = D_006A44E4;

    *out = 0x1C00;
    p->unk_770 = (p->unk_770 & ~0x2000) | 0x11000;
    FUN_00146e3c(p->unk_770);
}
}
