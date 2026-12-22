/* armcc 5.04 b82 matched TU. */
/* FUN_0043e640 (0x43E640): sets the byte at +8 to whether its second argument is 1. Written from the game's code. */
#include "global.h"

typedef struct Unk43E640 {
    /* 0x0 */ char unk_0[0x8];
    /* 0x8 */ u8 unk_8;
} Unk43E640;

extern "C" {

void FUN_0043e640(Unk43E640* self, s32 value) {
    self->unk_8 = value == 1;
}
}
