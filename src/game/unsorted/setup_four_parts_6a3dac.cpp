/* armcc 5.04 b82 matched TU. */
/* FUN_00128564 (0x128564): stores its argument in D_006A3DAC and sets up four of its parts in turn; returns 0. Written
 * from the game's code. */
#include "global.h"

typedef struct Unk128564 {
    /* 0x0 */ u32 unk_0;
    /* 0x4 */ char unk_4[4];
    /* 0x8 */ char unk_8[4];
    /* 0xC */ char unk_C[4];
} Unk128564;

extern "C" {

extern Unk128564* D_006A3DAC;
void FUN_00136624(u32* out);   // 0x136624
void FUN_0013653c(char* self); // 0x13653C
void FUN_0012833c(char* p);    // 0x12833C
void FUN_00136548(char* p);    // 0x136548

s32 FUN_00128564(Unk128564* p) {
    D_006A3DAC = p;
    FUN_00136624(&D_006A3DAC->unk_0);
    FUN_0013653c(D_006A3DAC->unk_4);
    FUN_0012833c(D_006A3DAC->unk_8);
    FUN_00136548(D_006A3DAC->unk_C);
    return 0;
}
}
