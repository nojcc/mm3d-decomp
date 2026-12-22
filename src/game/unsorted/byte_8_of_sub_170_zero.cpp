/* armcc 5.04 b82 matched TU. */
/* FUN_00602634 (0x602634): whether the byte at +8 of the object at +0x170 is zero. Written from the game's code. */
#include "global.h"

typedef struct Unk602634Sub {
    /* 0x0 */ char unk_0[0x8];
    /* 0x8 */ u8 unk_8;
} Unk602634Sub;

typedef struct Unk602634 {
    /* 0x0 */ char unk_0[0x170];
    /* 0x170 */ Unk602634Sub* unk_170;
} Unk602634;

extern "C" {

bool FUN_00602634(Unk602634* self) {
    return self->unk_170->unk_8 == 0;
}
}
