/* armcc 5.04 b82 matched TU. */
/* FUN_00233554 (0x233554): returns 0 unless the word at +0x11EDC of its second argument is 6; otherwise draws three
 * random numbers and returns 1. Written from the game's code. */
#include "global.h"

typedef struct Unk233554 {
    /* 0x0 */ char unk_0[0x11EDC];
    /* 0x11EDC */ s32 unk_11EDC;
} Unk233554;

extern "C" {

s32 FUN_00233554(void* self, Unk233554* play) {
    if (play->unk_11EDC != 6) {
        return 0;
    }
    Rand_ZeroOne();
    Rand_ZeroOne();
    Rand_ZeroOne();
    return 1;
}
}
