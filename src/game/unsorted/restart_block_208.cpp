/* armcc 5.04 b82 matched TU. */
/* FUN_00140e10 (0x140E10): hands the bytes written to the command buffer at +8 to FUN_001486cc if there are any, and
 * starts the buffer over at the address FUN_00136c28 reads for 0x208. Written from the game's code. */
#include "global.h"
#include "grezzo/gpu_command_buffer.h"
#include "grezzo/class_0063bc80.h"

typedef struct Unk140E10 {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ GpuCommandBuffer buf;
} Unk140E10;

extern "C" {

void FUN_00140e10(Unk140E10* self, Unk12593C* arg1) {
    u32 n = FUN_00146354(&self->buf);
    u32 value;

    if (n != 0) {
        FUN_001486cc(n);
    }
    FUN_00156acc(arg1);
    FUN_00136c28(0x208, &value);
    FUN_00132c2c(&self->buf, (u32*)value, 0x10000);
}
}
