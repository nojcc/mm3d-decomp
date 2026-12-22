/* armcc 5.04 b82 matched TU. */
/* FUN_00160b9c (0x160B9C): allocates 0x13618 bytes from the tail of the arena at +0x114 into the word at +8 of its
 * second argument and clears its halfword at +0x10. Written from the game's code. */
#include "global.h"

typedef struct Unk160B9CDst {
    /* 0x0 */ char unk_0[0x8];
    /* 0x8 */ void* buf;
    /* 0xC */ char unk_C[0x4];
    /* 0x10 */ u16 unk_10;
} Unk160B9CDst;

typedef struct TwoHeadArena TwoHeadArena;

typedef struct Unk160B9C {
    /* 0x0 */ char unk_0[0x114];
    /* 0x114 */ char tha[0x4];
} Unk160B9C;

extern "C" {

void* THA_AllocTailAlign16(TwoHeadArena* tha, size_t size); // 0x14C324

void FUN_00160b9c(Unk160B9C* self, Unk160B9CDst* dst) {
    dst->buf = THA_AllocTailAlign16((TwoHeadArena*)self->tha, 0x13618);
    dst->unk_10 = 0;
}
}
