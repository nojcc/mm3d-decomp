/* armcc 5.04 b82 matched TU. */
/* FUN_00140d84 (0x140D84): writes the register command that ends a list (0x23D), two words, after two words of zero if
 * the buffer is on a 16-byte boundary, so that the list ends on one. Written from the game's code. */
#include "grezzo/gpu_command_buffer.h"

typedef struct Unk140D84 {
    /* 0x0 */ GpuCommandBuffer* buf;
} Unk140D84;

extern "C" {

void FUN_00140d84(Unk140D84* self) {
    GpuCommandBuffer* buf = self->buf;
    u32* cur = GpuCommandBuffer_GetCur(buf);

    if (!(FUN_00146354(buf) & 15)) {
        *cur++ = 0;
        *cur++ = 0;
    }
    *cur++ = 1;
    *cur++ = 0xF023D;
    FUN_00167498(buf, cur);
}
}
