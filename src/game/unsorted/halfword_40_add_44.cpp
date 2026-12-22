/* armcc 5.04 b82 matched TU. */
/* FUN_004d76e8 (0x4D76E8): adds the halfword at +0x44 of its third argument to the one at +0x40. Written from the
 * game's code. */
#include "global.h"

typedef struct Unk4D76E8 {
    /* 0x00 */ char unk_00[0x40];
    /* 0x40 */ s16 unk_40;
    /* 0x42 */ char unk_42[0x2];
    /* 0x44 */ s16 unk_44;
} Unk4D76E8;

extern "C" {

void FUN_004d76e8(void* arg0, void* arg1, Unk4D76E8* arg2) {
    arg2->unk_40 += arg2->unk_44;
}
}
