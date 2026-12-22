/* armcc 5.04 b82 matched TU. */
/* FUN_0015dbbc (0x15DBBC): its second argument plus half the word at +0x18, plus that word times the word at +8 of the
 * object at +0. Written from the game's code. */
#include "global.h"

typedef struct Unk15DBBCSub {
    /* 0x0 */ char unk_0[0x8];
    /* 0x8 */ u32 unk_8;
} Unk15DBBCSub;

typedef struct Unk15DBBC {
    /* 0x0 */ Unk15DBBCSub* unk_0;
    /* 0x4 */ char unk_4[0x14];
    /* 0x18 */ u32 unk_18;
} Unk15DBBC;

extern "C" {

u32 FUN_0015dbbc(Unk15DBBC* self, u32 base) {
    return base + (self->unk_18 >> 1) + self->unk_18 * self->unk_0->unk_8;
}
}
