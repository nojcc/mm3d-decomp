/* armcc 5.04 b82 matched TU. */
/* FUN_003c2f28 (0x3C2F28): copies the byte at +1 of the object at +0x12CB8 to +0x12CCC, and returns 0. Written from the
 * game's code. */
#include "global.h"

typedef struct Unk3C2F28Sub {
    /* 0x0 */ char unk_0[0x1];
    /* 0x1 */ u8 unk_1;
} Unk3C2F28Sub;

typedef struct Unk3C2F28 {
    /* 0x00000 */ char unk_00000[0x12CB8];
    /* 0x12CB8 */ Unk3C2F28Sub* unk_12CB8;
    /* 0x12CBC */ char unk_12CBC[0x10];
    /* 0x12CCC */ u8 unk_12CCC;
} Unk3C2F28;

extern "C" {

s32 FUN_003c2f28(Unk3C2F28* self) {
    self->unk_12CCC = self->unk_12CB8->unk_1;
    return false;
}
}
