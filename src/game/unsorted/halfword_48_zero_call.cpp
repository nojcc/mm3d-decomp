/* armcc 5.04 b82 matched TU. */
/* FUN_004e9924 (0x4E9924): calls FUN_0050e900 with its first and third arguments and 0 when the halfword at +0x48 of
 * the third is 0. Written from the game's code. */
#include "global.h"

typedef struct Unk4E9924 {
    /* 0x0 */ char unk_0[0x48];
    /* 0x48 */ u16 unk_48;
} Unk4E9924;

extern "C" {

void FUN_0050e900(void* a, Unk4E9924* c, s32 value); // 0x50E900

void FUN_004e9924(void* a, void* b, Unk4E9924* c) {
    if (c->unk_48 == 0) {
        FUN_0050e900(a, c, 0);
    }
}
}
