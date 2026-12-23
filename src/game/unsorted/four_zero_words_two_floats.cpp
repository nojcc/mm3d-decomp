/* armcc 5.04 b82 matched TU. */
/* FUN_0019a150 (0x19A150): clears two floats and two words. Written from the game's code. */
#include "global.h"

typedef struct Unk19A150 {
    /* 0x0 */ f32 unk_0;
    /* 0x4 */ f32 unk_4;
    /* 0x8 */ s32 unk_8;
    /* 0xC */ s32 unk_C;
} Unk19A150;

extern "C" {

void FUN_0019a150(Unk19A150* self) {
    self->unk_0 = 0.0f;
    self->unk_4 = 0.0f;
    self->unk_8 = 0;
    self->unk_C = 0;
}
}
