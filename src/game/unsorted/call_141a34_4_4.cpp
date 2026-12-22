/* armcc 5.04 b82 matched TU. */
/* FUN_00125a14 (0x125A14): calls FUN_00141a34 on the buffer at +0 with 4, 4 and its second argument. Written from the
 * game's code. */
#include "global.h"

typedef struct GpuCommandBuffer GpuCommandBuffer;

typedef struct Unk125A14 {
    /* 0x0 */ GpuCommandBuffer* buf;
} Unk125A14;

extern "C" {

void FUN_00141a34(GpuCommandBuffer* buf, u32 index, s32 count, const u32* data); // 0x141A34

void FUN_00125a14(Unk125A14* self, const u32* data) {
    FUN_00141a34(self->buf, 4, 4, data);
}
}
