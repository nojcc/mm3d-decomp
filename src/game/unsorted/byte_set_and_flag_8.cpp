/* armcc 5.04 b82 matched TU. */
/* FUN_005d61cc (0x5D61CC): stores its second argument in the byte at +0x2C and sets bit 0x08 of the halfword at
 * +0x20, when it changes. FUN_005d61ec (0x5D61EC): stores its second argument in the byte at +0x2D and sets bit 0x08
 * of the halfword at +0x20, when it changes. Written from the game's code. */
#include "global.h"

typedef struct Unk5D61CC {
    /* 0x0 */ char unk_0[0x20];
    /* 0x20 */ u16 unk_20;
    /* 0x22 */ char unk_22[0xA];
    /* 0x2C */ u8 unk_2C;
} Unk5D61CC;

typedef struct Unk5D61EC {
    /* 0x0 */ char unk_0[0x20];
    /* 0x20 */ u16 unk_20;
    /* 0x22 */ char unk_22[0xB];
    /* 0x2D */ u8 unk_2D;
} Unk5D61EC;

extern "C" {

void FUN_005d61cc(Unk5D61CC* self, u8 value) {
    if (self->unk_2C != value) {
        self->unk_2C = value;
        self->unk_20 |= 8;
    }
}

void FUN_005d61ec(Unk5D61EC* self, u8 value) {
    if (self->unk_2D != value) {
        self->unk_2D = value;
        self->unk_20 |= 8;
    }
}
}
