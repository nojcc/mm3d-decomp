/* armcc 5.04 b82 matched TU. */
/* FUN_004c2298 (0x4C2298): calls FUN_0022c284 with its arguments and 0x219, then stores 0x8000 in the halfword at
 * +0x11DF8 of its second. Written from the game's code. */
#include "global.h"

typedef struct Unk4C2298 {
    /* 0x0 */ char unk_0[0x11DF8];
    /* 0x11DF8 */ u16 unk_11DF8;
} Unk4C2298;

extern "C" {

void FUN_0022c284(void* a, Unk4C2298* b, s32 c); // 0x22C284

void FUN_004c2298(void* a, Unk4C2298* b) {
    FUN_0022c284(a, b, 0x219);
    b->unk_11DF8 = 0x8000;
}
}
