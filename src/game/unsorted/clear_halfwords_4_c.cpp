/* armcc 5.04 b82 matched TU. */
/* FUN_001913c0 (0x1913C0): clears the halfwords at +4 and +0xC. Actor_UpdateAll calls it. Written from the game's code.
 * FUN_0016ea50 (0x16EA50): the address of the one at 0x7281A8, which Actor_UpdateAll hands to FUN_001913c0. */
#include "global.h"

typedef struct Unk1913C0 {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ s16 unk_4;
    /* 0x6 */ char unk_6[0x6];
    /* 0xC */ s16 unk_C;
} Unk1913C0;

extern "C" {

extern Unk1913C0 D_007281A8; // 0x7281A8

void FUN_001913c0(Unk1913C0* self) {
    self->unk_4 = 0;
    self->unk_C = 0;
}

Unk1913C0* FUN_0016ea50(void) {
    return &D_007281A8;
}
}
