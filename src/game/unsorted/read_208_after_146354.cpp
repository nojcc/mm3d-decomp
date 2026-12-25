/* armcc 5.04 b82 matched TU. */
/* FUN_005e6600 (0x5E6600): hands the bytes written to the command buffer at +8 to FUN_001486cc if there are any, then
 * starts the buffer over at the address FUN_00136c28 reads for 0x208. Written from the game's code. */
#include "grezzo/gpu_command_buffer.h"

typedef struct Unk5E6600 {
    /* 0x0 */ char unk_0[0x8];
    /* 0x8 */ GpuCommandBuffer buf;
} Unk5E6600;

extern "C" {

void FUN_005e6600(void* model) {
    Unk5E6600* self = (Unk5E6600*)model;
    u32 value;
    u32 amount = FUN_00146354(&self->buf);

    if (amount != 0) {
        FUN_001486cc(amount);
    }
    FUN_00136c28(0x208, &value);
    FUN_00132c2c(&self->buf, (u32*)value, 0x10000);
}
}
