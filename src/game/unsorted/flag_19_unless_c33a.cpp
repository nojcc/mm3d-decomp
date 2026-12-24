/* armcc 5.04 b82 matched TU. */
/* FUN_003c1d04 (0x3C1D04): sets the byte at +0x19 of an object it reaches through its second argument to whether
 * its first argument's halfword at +0xC33A is 0. Written from the game's code. */
#include "global.h"

typedef struct Unk3C1D04C {
    /* 0x00 */ char unk_00[0x19];
    /* 0x19 */ u8 unk_19;
} Unk3C1D04C;

typedef struct Unk3C1D04B {
    /* 0x00 */ char unk_00[0x94];
    /* 0x94 */ Unk3C1D04C* unk_94;
} Unk3C1D04B;

typedef struct Unk3C1D04A {
    /* 0x00 */ char unk_00[0x18];
    /* 0x18 */ Unk3C1D04B* unk_18;
} Unk3C1D04A;

typedef struct Unk3C1D04 {
    /* 0x0000 */ char unk_0000[0xC33A];
    /* 0xC33A */ u16 unk_C33A;
} Unk3C1D04;

extern "C" {

void FUN_003c1d04(Unk3C1D04* self, Unk3C1D04A* arg1) {
    Unk3C1D04C* target = arg1->unk_18->unk_94;
    s32 enabled;

    if (self->unk_C33A != 0) {
        enabled = false;
    } else {
        enabled = true;
    }
    target->unk_19 = enabled;
}
}
