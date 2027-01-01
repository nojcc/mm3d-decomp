/* RVCT 4.1 b1049 matched TU. */
/* FUN_001bde88 (0x1BDE88): writes part of the bound vertex or index buffer, by OpenGL's numbers: into the allocations
 * its location has, with the processor's copy flushed or a DMA request added. Written from the game's code. */
#include "global.h"
#include "unk_136624.h"
#include "unk_6a3dd0.h"

extern "C" {

void FUN_001bde88(u32 target, u32 offset, s32 size, const void* data) {
    Unk136624* state = D_006A44E4;
    Unk148234Binding* binding;

    if (size == 0) {
        return;
    }
    switch (target) {
        case 0x8892: // GL_ARRAY_BUFFER
            binding = D_006A3DD0.state->arrayBuffer;
            break;
        case 0x8893: // GL_ELEMENT_ARRAY_BUFFER
            binding = D_006A3DD0.state->elementArrayBuffer;
            break;
        default:
            return;
    }
    Unk148234Buffer* buffer = binding->buffer;
    switch (buffer->unk_18) {
        case 0x2010000:
            FUN_0016b9b8((u8*)buffer->data + offset, size);
            break;
        case 0x2020000:
        case 0x2030000:
            FUN_00180aec((u32)buffer->data + offset, (u32)data, size);
            break;
        case 0x1010000:
            memcpy((u8*)buffer->unk_04 + offset, data, size);
            FUN_0016b9b8((u8*)buffer->unk_04 + offset, size);
            break;
        case 0x1020000:
        case 0x1030000:
            memcpy((u8*)buffer->unk_04 + offset, data, size);
            FUN_00180aec((u32)buffer->data + offset, (u32)buffer->unk_04 + offset, size);
            break;
    }
    state->flags |= 2;
}
}
