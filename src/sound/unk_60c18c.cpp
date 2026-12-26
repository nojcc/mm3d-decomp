/* RVCT 4.1 b1049 matched TU. */
/* FUN_0060c18c (0x60C18C): the size of the block whose type is 0x4000, one of a file's three. The game's code looks
 * through all three and does not test for finding none. Written from the game's code. */
#include "sound/wave_file.h"

struct Unk60C18C {
    /* 0x00 */ char unk_00[0x14];
    /* 0x14 */ Unk60EC9CBlock blocks[3];
};

extern "C" {

u32 FUN_0060c18c(const Unk60C18C* file) {
    const Unk60EC9CBlock* block;

    if (file->blocks[0].type == 0x4000) {
        block = &file->blocks[0];
    } else if (file->blocks[1].type == 0x4000) {
        block = &file->blocks[1];
    } else if (file->blocks[2].type == 0x4000) {
        block = &file->blocks[2];
    } else {
        block = NULL;
    }
    return block->size;
}
}
