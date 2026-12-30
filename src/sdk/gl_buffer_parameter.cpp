/* RVCT 4.1 b1049 matched TU. */
/* FUN_00148234 (0x148234): a parameter of the bound vertex or index buffer, by OpenGL's numbers. Written from the
 * game's code. */
#include "global.h"
#include "unk_6a3dd0.h"

extern "C" {

void FUN_00148234(s32 target, s32 name, s32* out) {
    Unk148234Binding* binding;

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
    switch (name) {
        case 0x8764: // GL_BUFFER_SIZE
            *out = buffer->size;
            break;
        case 0x8765: // GL_BUFFER_USAGE
            *out = buffer->usage;
            break;
        case 0x6791:
            *out = (s32)buffer->data;
            break;
    }
}
}
