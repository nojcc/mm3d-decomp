/* armcc 5.04 b82. */
/* GpuCommandBuffer_GetCur: one load and a return, so armlink's --inline replaced each call to it with the load and
 * --remove dropped it (symbols/removed.csv); 0x5E6894 still has the call's mov r0, r5 in front of the load. Written
 * from the game's code; no assert string names the file. */
#include "grezzo/gpu_command_buffer.h"

u32* GpuCommandBuffer_GetCur(GpuCommandBuffer* buf) {
    return buf->cur;
}
