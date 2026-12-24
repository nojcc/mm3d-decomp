/* armcc 5.04 b82 matched TU. */
/* FUN_0030bc30 (0x30BC30): sets its animation by the halfword at +0x8AA, and its next function. Written from the
 * game's code. */
#include "global.h"

struct Unk30BC30;
typedef void (*Unk30BC30ActionFunc)(struct Unk30BC30* self, PlayState* play);
typedef struct Unk30BC30 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x640];
    /* 0x838 */ Unk30BC30ActionFunc actionFunc;
    /* 0x83C */ char unk_83C[0x68];
    /* 0x8A4 */ s16 unk_8A4;
    /* 0x8A6 */ char unk_8A6[0x2];
    /* 0x8A8 */ s16 unk_8A8;
    /* 0x8AA */ s16 unk_8AA;
    /* 0x8AC */ char unk_8AC[0x2];
    /* 0x8AE */ s16 unk_8AE;
    /* 0x8B0 */ char unk_8B0[0xA];
    /* 0x8BA */ s16 unk_8BA;
} Unk30BC30;

extern "C" {

void FUN_0030bc30(Unk30BC30* self) {
    FUN_002f6dcc(self, (self->unk_8AA == 0) ? 6 : 2);
    self->unk_8AE = 0;
    self->unk_8A8 = 0;
    self->unk_8BA = 0;
    self->unk_8A4 = 45;
    self->actionFunc = FUN_0056d4a4;
}
}
