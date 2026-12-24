/* armcc 5.04 b82 matched TU. */
/* FUN_005eca2c (0x5ECA2C): writes the stencil's state. Written from the game's code. */
#include "global.h"

struct Unk5ECA2CStencil {
    u8 on, func, ref, readMask, fail, zfail, pass, writeMask;
};
struct Unk5ECAB0Buffer {
    /* 0x0 */ char unk_0[0x8];
    /* 0x8 */ u32* end;
};
struct Unk5ECAB0 {
    Unk5ECAB0Buffer* buf;
};

extern "C" {

#ifdef NON_MATCHING
// The code is the game's, but config/us/functions.csv keeps FUN_00167498, which it calls, inside another function's
// row.
void FUN_005eca2c(Unk5ECAB0* self, const Unk5ECA2CStencil* s) {
    u32 test = (s->on != 0) | s->func << 4 | s->writeMask << 8 | s->ref << 16 | s->readMask << 24;
    u32 op = s->fail | s->zfail << 4 | s->pass << 8;
    u32* p = self->buf->end;

    *p++ = test;
    *p++ = 0xF0105;
    *p++ = op;
    *p++ = 0xF0106;
    FUN_00167498(self->buf, p);
}
#endif
}
