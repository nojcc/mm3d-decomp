/* armcc 5.04 b82 matched TU. */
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

static inline s32 InFirst(Unk614220* self) {
    return self->unk_1B4 - self->unk_2D4 < self->unk_2D8;
}

static inline void Move(s32* x, f32 by) {
    *x = (s32)(*x + by);
}

extern "C" {

void FUN_00614220(char* base) {
    Unk614220* self = (Unk614220*)(base - 0xC);
    self->unk_1B8 = 0;
    if (InFirst(self)) {
        self->unk_1B8 = 32;
    }
    self->unk_1B8 += self->unk_11C;
}
}
