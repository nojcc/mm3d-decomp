/* armcc 5.04 b82 matched TU. */
/* FUN_00612b0c (0x612B0C): the word at +0x28 when the word at +4 and the byte at +0x50 are both set, else 0. Written
 * from the game's code. */
#include "global.h"

typedef struct Unk612B0C {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ void* unk_4;
    /* 0x8 */ char unk_8[0x20];
    /* 0x28 */ u32 unk_28;
    /* 0x2C */ char unk_2C[0x24];
    /* 0x50 */ u8 unk_50;
} Unk612B0C;

extern "C" {

u32 FUN_00612b0c(Unk612B0C* self) {
    if (self->unk_4 != NULL && self->unk_50) {
        return self->unk_28;
    }
    return 0;
}
}
