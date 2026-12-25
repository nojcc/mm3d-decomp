// A GPU command buffer that Grezzo's draw code writes PICA200 register commands into: FUN_00132c2c (0x132C2C) sets it
// up, FUN_00141a34 (0x141A34) appends to it and stores the write pointer back, and the pointer has a getter and a
// setter.
#ifndef MM3D_GREZZO_GPU_COMMAND_BUFFER_H
#define MM3D_GREZZO_GPU_COMMAND_BUFFER_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct GpuCommandBuffer {
    /* 0x0 */ u32 size;   // 0x10000 from both callers of FUN_00132c2c
    /* 0x4 */ u32* start; // where the first command word went
    /* 0x8 */ u32* cur;   // where the next one goes
} GpuCommandBuffer;

// Writes count float vectors (x, y, z, w each) to the vertex shader's float uniforms from index on, as the
// commands for registers 0x2C0 and 0x2C1 (w first); data is the vectors' words.
void FUN_00141a34(GpuCommandBuffer* buf, u32 index, s32 count, const u32* data); // 0x141A34

void FUN_00132c2c(GpuCommandBuffer* buf, u32* start, u32 size); // 0x132C2C: starts the buffer over at start
u32 FUN_00146354(GpuCommandBuffer* buf);                        // 0x146354: the bytes written since start
u32* GpuCommandBuffer_GetCur(GpuCommandBuffer* buf);            // no copy in the game (symbols/removed.csv)
void FUN_00167498(GpuCommandBuffer* buf, u32* cur);             // 0x167498: sets cur

#ifdef __cplusplus
}
#endif

#endif
