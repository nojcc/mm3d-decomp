/* armcc 5.04 b82 matched TU. */
/* FUN_0027cd90 (0x27CD90): sets the floats at +0x29C to 13 and 100. Written from the game's code. */
#include "global.h"

typedef struct Unk27CD90 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0xA4];
    /* 0x29C */ f32 unk_29C;
    /* 0x2A0 */ f32 unk_2A0;
} Unk27CD90;

extern "C" {

void FUN_0027cd90(Unk27CD90* self) {
    self->unk_2A0 = 100.0f;
    self->unk_29C = 13.0f;
}
}
