/* armcc 5.04 b82 matched TU. */
/* FUN_005e6c20 (0x5E6C20): flips the signed byte at +1 between 0 and 1. Written from the game's code. */
#include "global.h"

typedef struct Unk5E6C20 {
    /* 0x0 */ char unk_0[0x1];
    /* 0x1 */ s8 unk_1;
} Unk5E6C20;

extern "C" {

void FUN_005e6c20(Unk5E6C20* self) {
    self->unk_1 = 1 - self->unk_1;
}
}
