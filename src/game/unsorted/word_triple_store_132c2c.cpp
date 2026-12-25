/* armcc 5.04 b82 matched TU. */
/* FUN_00132c2c (0x132C2C): starts a command buffer over, with its size and where its words go. FUN_00146354 (0x146354):
 * the number of bytes written to it since. Written from the game's code. */
#include "grezzo/gpu_command_buffer.h"

extern "C" {

void FUN_00132c2c(GpuCommandBuffer* buf, u32* start, u32 size) {
    buf->start = start;
    buf->size = size;
    buf->cur = start;
}

u32 FUN_00146354(GpuCommandBuffer* buf) {
    return (u8*)buf->cur - (u8*)buf->start;
}
}
