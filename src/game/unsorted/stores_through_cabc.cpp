/* armcc 5.04 b82 matched TU. */
/* FUN_0014f3e4 (0x14F3E4): stores its first argument at +0x154 of its third and its second at +0x30 of the object at
 * +0xCABC of its third. FUN_0014f3fc (0x14F3FC): stores its first argument at +0x158 of its third and its second at
 * +0x64 of the object at +0xCABC of its third. Written from the game's code. */
#include "global.h"

typedef struct Unk14F3E4Sub {
    /* 0x0 */ char unk_0[0x30];
    /* 0x30 */ u32 unk_30;
} Unk14F3E4Sub;

typedef struct Unk14F3E4 {
    /* 0x0 */ char unk_0[0x154];
    /* 0x154 */ u32 unk_154;
    /* 0x158 */ char unk_158[0xC964];
    /* 0xCABC */ Unk14F3E4Sub* unk_CABC;
} Unk14F3E4;

typedef struct Unk14F3FCSub {
    /* 0x0 */ char unk_0[0x64];
    /* 0x64 */ u32 unk_64;
} Unk14F3FCSub;

typedef struct Unk14F3FC {
    /* 0x0 */ char unk_0[0x158];
    /* 0x158 */ u32 unk_158;
    /* 0x15C */ char unk_15C[0xC960];
    /* 0xCABC */ Unk14F3FCSub* unk_CABC;
} Unk14F3FC;

extern "C" {

void FUN_0014f3e4(u32 a, u32 b, Unk14F3E4* self) {
    Unk14F3E4Sub* sub = self->unk_CABC;

    self->unk_154 = a;
    sub->unk_30 = b;
}

void FUN_0014f3fc(u32 a, u32 b, Unk14F3FC* self) {
    Unk14F3FCSub* sub = self->unk_CABC;

    self->unk_158 = a;
    sub->unk_64 = b;
}
}
