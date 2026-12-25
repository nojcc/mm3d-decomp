/* RVCT 4.1 b1049 matched TU. */
/* FUN_00148234 (0x148234): a parameter of the bound vertex or index buffer, by OpenGL's numbers. Written from the
 * game's code. */
#include "global.h"

typedef struct Unk148234Buffer {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ char unk_04[0x8];
    /* 0x0C */ s32 size;
    /* 0x10 */ s32 usage;
} Unk148234Buffer;

typedef struct Unk148234Binding {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ Unk148234Buffer* buffer;
} Unk148234Binding;

typedef struct Unk6A3DD0 {
    /* 0x000 */ char unk_000[0x808];
    /* 0x808 */ Unk148234Binding* arrayBuffer;
    /* 0x80C */ Unk148234Binding* elementArrayBuffer;
} Unk6A3DD0;

extern "C" {
extern Unk6A3DD0* D_006A3DD0;

void FUN_00148234(s32 target, s32 name, s32* out) {
    Unk148234Binding* binding;

    switch (target) {
        case 0x8892: // GL_ARRAY_BUFFER
            binding = D_006A3DD0->arrayBuffer;
            break;
        case 0x8893: // GL_ELEMENT_ARRAY_BUFFER
            binding = D_006A3DD0->elementArrayBuffer;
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
            *out = buffer->unk_00;
            break;
    }
}
}
