// A GPU command buffer that Grezzo's draw code writes PICA200 register commands into. Only the write pointer is
// known: FUN_00141a34 (0x141A34) appends to it and stores it back, and it has a getter and a setter.
#ifndef MM3D_GREZZO_GPU_COMMAND_BUFFER_H
#define MM3D_GREZZO_GPU_COMMAND_BUFFER_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct GpuCommandBuffer {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ u32* cur; // where the next command word goes
} GpuCommandBuffer;

// Writes count float vectors (x, y, z, w each) to the vertex shader's float uniforms from index on, as the
// commands for registers 0x2C0 and 0x2C1 (w first); data is the vectors' words.
void FUN_00141a34(GpuCommandBuffer* buf, u32 index, s32 count, const u32* data); // 0x141A34

u32* GpuCommandBuffer_GetCur(GpuCommandBuffer* buf); // no copy in the game (symbols/removed.csv)
void FUN_00167498(GpuCommandBuffer* buf, u32* cur);  // 0x167498: sets cur

#ifdef __cplusplus
}
#endif

#endif
