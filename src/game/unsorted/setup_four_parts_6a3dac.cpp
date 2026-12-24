/* armcc 5.04 b82 matched TU. */
/* FUN_00128564 (0x128564): stores its argument in D_006A3DAC and sets up four of its parts in turn; returns 0. Written
 * from the game's code. */
#include "global.h"

typedef struct Unk128564 {
    /* 0x0 */ u32 unk_0;
    /* 0x4 */ u32 unk_4;
    /* 0x8 */ u32 unk_8;
    /* 0xC */ u32 unk_C;
} Unk128564;

extern "C" {

void FUN_00136624(u32* out); // 0x136624
void FUN_0013653c(u32* out); // 0x13653C: stores 1
void FUN_0012833c(u32* out); // 0x12833C: stores 0x42 first
void FUN_00136548(u32* out); // 0x136548: stores a word of flags

s32 FUN_00128564(Unk128564* p) {
    D_006A3DAC = p;
    FUN_00136624(&D_006A3DAC->unk_0);
    FUN_0013653c(&D_006A3DAC->unk_4);
    FUN_0012833c(&D_006A3DAC->unk_8);
    FUN_00136548(&D_006A3DAC->unk_C);
    return 0;
}
}
