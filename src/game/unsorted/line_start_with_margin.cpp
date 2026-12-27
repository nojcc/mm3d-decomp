/* armcc 5.04 b82. FUN_00614220 is NON_MATCHING: see the comment on it. */
/* FUN_00614220 (0x614220): starts a line at the left, past its margin when it is one of the first. Written from the
 * game's code. */
#include "global.h"

struct Unk614220 {
    /* 0x000 */ char unk_000[0x11C];
    /* 0x11C */ f32 unk_11C;
    /* 0x120 */ char unk_120[0x94];
    /* 0x1B4 */ s32 unk_1B4;
    /* 0x1B8 */ s32 unk_1B8;
    /* 0x1BC */ char unk_1BC[0x118];
    /* 0x2D4 */ s32 unk_2D4;
    /* 0x2D8 */ s32 unk_2D8;
}; // size = 0x2DC

extern "C" {

#ifdef NON_MATCHING
// 11 words off. It matches with the test in a helper that nothing shows the game has, which is steering (CONTRIBUTING
// section 6).
void FUN_00614220(char* base) {
    Unk614220* self = (Unk614220*)(base - 0xC);
    self->unk_1B8 = 0;
    if (self->unk_1B4 - self->unk_2D4 < self->unk_2D8) {
        self->unk_1B8 = 32;
    }
    self->unk_1B8 += self->unk_11C;
}
#endif
}
