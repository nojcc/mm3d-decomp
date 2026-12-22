/* armcc 5.04 b82 matched TU. */
/* FUN_0011b02c (0x11B02C): stores its two arguments in the arrays at +0x134 and +0x140 of D_007B2700, at the index in
 * its word at +0x124. Written from the game's code. */
#include "global.h"

typedef struct Unk7B2700 {
    /* 0x000 */ char unk_000[0x124];
    /* 0x124 */ s32 index;
    /* 0x128 */ char unk_128[0xC];
    /* 0x134 */ u32 unk_134[3];
    /* 0x140 */ u32 unk_140[3];
} Unk7B2700;

extern "C" {

extern Unk7B2700 D_007B2700;

void FUN_0011b02c(u32 a, u32 b) {
    D_007B2700.unk_134[D_007B2700.index] = a;
    D_007B2700.unk_140[D_007B2700.index] = b;
}
}
