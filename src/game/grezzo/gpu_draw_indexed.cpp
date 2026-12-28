/* armcc 5.04 b82 matched TU. */
/* FUN_00156f98 (0x156F98): writes the registers that draw a count of vertices by their indices, through the buffer
 * in use (include/grezzo/gpu_command_buffer.h). Written from the game's code: no zeldaret counterpart. */
#include "grezzo/gpu_command_buffer.h"

extern "C" {

s32 FUN_00167aa4(s32 id); // 0x167AA4: the primitive a mode draws

void FUN_00156f98(Unk140E10* self, s32 mode, s32 count, s32 type, u32 offset) {
    u32 index = self->unk_04 + offset;

    if (type == 0x1403) { // 16-bit indices
        index |= 0x80000000;
    } else if (type == 0x1401) { // 8-bit indices
        index &= ~0x80000000;
    }

    u32* cur = GpuCommandBuffer_GetCur(self->cur);

    *cur++ = (mode == 4) << 8;
    *cur++ = 0x20229;
    *cur++ = (mode == 4) << 8;
    *cur++ = 0x20253;
    *cur++ = FUN_00167aa4(mode) << 8;
    *cur++ = 0x2025E;
    *cur++ = 1;
    *cur++ = 0xF025F;
    *cur++ = index;
    *cur++ = 0xF0227;
    *cur++ = count;
    *cur++ = 0xF0228;
    *cur++ = 0;
    *cur++ = 0x10245;
    *cur++ = 1;
    *cur++ = 0xF022F;
    *cur++ = 1;
    *cur++ = 0x10245;
    *cur++ = 1;
    *cur++ = 0xF0231;
    *cur++ = 0;
    *cur++ = 0x8025E;
    *cur++ = 0;
    *cur++ = 0x8025E;
    FUN_00167498(self->cur, cur);
}
}
