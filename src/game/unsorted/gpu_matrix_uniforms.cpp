/* armcc 5.04 b82 matched TU. */
/* Two functions that load rows of matrices into the vertex shader's float uniforms (FUN_00141a34). FUN_001259b8
 * (0x1259B8) loads count vectors from uniform 20 on, at most 30 with one command. FUN_00167914 (0x167914) loads matrix
 * `index`: four rows from uniform 10 for the first, which it copies to its stack before, and three from 11 + 3 * index
 * for the others. Written from the game's code; no assert string names the file. */
#include "grezzo/gpu_command_buffer.h"

#define FIRST_UNIFORM 20
#define VECTORS_PER_COMMAND 30

extern "C" {

void FUN_001259b8(Unk140E10* self, const u32* data, s32 count) {
    u32 index = FIRST_UNIFORM;

    while (count > VECTORS_PER_COMMAND) {
        FUN_00141a34(self->cur, index, VECTORS_PER_COMMAND, data);
        count -= VECTORS_PER_COMMAND;
        index += VECTORS_PER_COMMAND;
        data += VECTORS_PER_COMMAND * 4;
    }
    FUN_00141a34(self->cur, index, count, data);
}

void FUN_00167914(Unk140E10* self, s32 index, const f32* mtx) {
    if (index == 0) {
        Mtx44 first(*(const Mtx44*)mtx);

        FUN_00141a34(self->cur, 10, 4, (const u32*)&first);
    } else {
        FUN_00141a34(self->cur, 11 + index * 3, 3, (const u32*)mtx);
    }
}
}
