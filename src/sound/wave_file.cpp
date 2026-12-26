/* RVCT 4.1 b1049 matched TU. */
/* Wave files (include/sound/wave_file.h). FUN_0060ec9c (0x60EC9C) gives the block whose type is 0x7001, the samples',
 * or NULL without one; FUN_0060ed7c (0x60ED7C) where the samples at an offset are. Written from the game's code. */
#include "sound/wave_file.h"

static inline const Unk60EC9CBlock* FindBlock(const Unk60EC9CBlock* blocks, s32 count, u16 type) {
    const Unk60EC9CBlock* found = NULL;

    for (s32 i = 0; i < count; i++) {
        if (blocks[i].type == type) {
            found = &blocks[i];
            break;
        }
    }
    return found;
}

extern "C" {

const void* FUN_0060ec9c(const Unk60EC9C* file) {
    const void* contents = NULL;
    const Unk60EC9CBlock* block = FindBlock(file->blocks, file->blockCount, 0x7001);

    if (block != NULL && block->offset != 0) {
        contents = (const u8*)file + block->offset;
    }
    return contents;
}

const void* FUN_0060ed7c(const Unk5D5440* self, u32 offset) {
    return (const u8*)self->data + offset;
}
}
