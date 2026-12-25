/* armcc 5.04 b82 matched TU. */
/* FUN_00141b28 (0x141B28): sets the command buffer the draw code writes to. Written from the game's code; no assert
 * string names the file. */
#include "grezzo/gpu_command_buffer.h"

extern "C" {

void FUN_00141b28(Unk140E10* self, GpuCommandBuffer* buf) {
    self->cur = buf;
}
}
