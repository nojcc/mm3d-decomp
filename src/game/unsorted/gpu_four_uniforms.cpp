/* armcc 5.04 b82 matched TU. */
/* FUN_00141a20 (0x141A20): loads four vectors into the vertex shader's float uniforms from index 0, through the
 * GPU command buffer its object holds at +0 (FUN_00141a34). Written from the game's code. */
#include "global.h"
#include "grezzo/gpu_command_buffer.h"

typedef struct Unk141A20 {
    /* 0x0 */ GpuCommandBuffer* unk_0;
} Unk141A20;

extern "C" {

void FUN_00141a20(Unk141A20* self, const u32* data) {
    FUN_00141a34(self->unk_0, 0, 4, data);
}
}
