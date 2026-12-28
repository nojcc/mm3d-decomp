/* armcc 5.04 b82 matched TU. */
/* FUN_0015b8f0 (0x15B8F0): clears the two words of D_006A40BC. Written from the game's code. */
#include "global.h"

struct Unk6A40BC {
    /* 0x0 */ s32 unk_0;
    /* 0x4 */ s32 unk_4;
};

extern "C" {

extern Unk6A40BC D_006A40BC; // 0x6A40BC

void FUN_0015b8f0(void) {
    D_006A40BC.unk_0 = 0;
    D_006A40BC.unk_4 = 0;
}
}
