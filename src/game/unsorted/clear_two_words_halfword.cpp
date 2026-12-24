/* armcc 5.04 b82 matched TU. */
/* FUN_001e0050 (0x1E0050): clears two words and the halfword after them. Written from the game's code. */
#include "global.h"

typedef struct Unk1E0050 {
    /* 0x0 */ s32 unk_0;
    /* 0x4 */ s32 unk_4;
    /* 0x8 */ s16 unk_8;
} Unk1E0050;

extern "C" {

void FUN_001e0050(Unk1E0050* self) {
    self->unk_0 = 0;
    self->unk_4 = 0;
    self->unk_8 = 0;
}
}
