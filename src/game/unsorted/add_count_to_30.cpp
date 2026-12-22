/* armcc 5.04 b82 matched TU. */
/* FUN_001d6430 (0x1D6430): adds what FUN_001d9984 returns for D_007C1754 to the word at +0x30, unless it is negative.
 * Written from the game's code. */
#include "global.h"

typedef struct Unk1D6430 {
    /* 0x0 */ char unk_0[0x30];
    /* 0x30 */ s32 unk_30;
} Unk1D6430;

extern "C" {

extern char D_007C1754;
s32 FUN_001d9984(void* p); // 0x1D9984

void FUN_001d6430(Unk1D6430* self) {
    s32 value = FUN_001d9984(&D_007C1754);

    if (value >= 0) {
        self->unk_30 += value;
    }
}
}
