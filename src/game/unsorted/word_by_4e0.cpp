/* armcc 5.04 b82 matched TU. */
/* FUN_0013620c (0x13620C): word N of the array at +0x3D4, where N is the word at +0x4E0, when the byte at +0x178 is 0
 * or 6 and the one at +0x179 is set, else -1. Written from the game's code. */
#include "global.h"

typedef struct Unk13620C {
    /* 0x0 */ char unk_0[0x178];
    /* 0x178 */ u8 unk_178;
    /* 0x179 */ u8 unk_179;
    /* 0x17A */ char unk_17A[0x25A];
    /* 0x3D4 */ s32 unk_3D4[1];
    /* 0x3D8 */ char unk_3D8[0x108];
    /* 0x4E0 */ s32 unk_4E0;
} Unk13620C;

extern "C" {

s32 FUN_0013620c(Unk13620C* self) {
    if ((self->unk_178 == 0 || self->unk_178 == 6) && self->unk_179) {
        return self->unk_3D4[self->unk_4E0];
    }
    return -1;
}
}
