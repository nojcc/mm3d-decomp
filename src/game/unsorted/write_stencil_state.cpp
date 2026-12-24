/* armcc 5.04 b82 matched TU. */
/* FUN_005eca2c (0x5ECA2C): writes the stencil's state. Written from the game's code. */
#include "grezzo/gpu_command_buffer.h"

struct Unk5ECA2CStencil {
    u8 on, func, ref, readMask, fail, zfail, pass, writeMask;
};
struct Unk5ECAB0 {
    /* 0x0 */ GpuCommandBuffer* buf;
};

extern "C" {

void FUN_005eca2c(Unk5ECAB0* self, const Unk5ECA2CStencil* s) {
    u32 test = (s->on != 0) | s->func << 4 | s->writeMask << 8 | s->ref << 16 | s->readMask << 24;
    u32 op = s->fail | s->zfail << 4 | s->pass << 8;
    u32* p = GpuCommandBuffer_GetCur(self->buf);

    *p++ = test;
    *p++ = 0xF0105;
    *p++ = op;
    *p++ = 0xF0106;
    FUN_00167498(self->buf, p);
}
}
