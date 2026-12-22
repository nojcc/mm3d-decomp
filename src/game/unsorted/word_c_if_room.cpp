/* armcc 5.04 b82 matched TU. */
/* FUN_0048a73c (0x48A73C): stores its argument at +0xC and returns 1 when the word at +4 minus the word at +8 is at
 * least it, else returns 0. Written from the game's code. */
#include "global.h"

typedef struct Unk48A73C {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ u32 unk_4;
    /* 0x8 */ u32 unk_8;
    /* 0xC */ u32 unk_C;
} Unk48A73C;

extern "C" {

bool FUN_0048a73c(Unk48A73C* self, u32 value) {
    if (self->unk_4 - self->unk_8 < value) {
        return false;
    }
    self->unk_C = value;
    return true;
}
}
