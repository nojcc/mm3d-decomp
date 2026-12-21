/* armcc 5.04 b82 matched TU. */
/* FUN_00141a34 (0x141A34): appends the commands that load count vectors into the vertex shader's float uniforms
 * (PICA200 registers 0x2C0 and 0x2C1, each vector written w first) to a GPU command buffer, then a padding word.
 * Written from the game's code: no zeldaret counterpart, and no assert string names the file, so the name is a
 * placeholder. */
#include "grezzo/gpu_command_buffer.h"

extern "C" {

void FUN_00141a34(GpuCommandBuffer* buf, u32 index, s32 count, const u32* data) {
    u32* cmd;
    s32 n;

    if (count < 1) {
        return;
    }
    cmd = buf->cur;
    *cmd++ = index | 0x80000000;
    *cmd++ = 0x000F02C0;
    *cmd++ = data[3];
    n = count * 4;
    *cmd++ = 0x000F02C1 | ((n - 1) << 20);
    *cmd++ = data[2];
    *cmd++ = data[1];
    *cmd++ = data[0];
    data += 4;
    while ((n -= 4) > 0) {
        *cmd++ = data[3];
        *cmd++ = data[2];
        *cmd++ = data[1];
        *cmd++ = data[0];
        data += 4;
    }
    *cmd++ = 0;
    buf->cur = cmd;
}
}
