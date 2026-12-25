/* RVCT 4.1 b1049 matched TU. */
/* FUN_0017bc34 (0x17BC34): fills a block with a value when the heap's flag 2 is set. The frame heap's functions
 * (src/sdk/drop_frames.cpp) reach it through FUN_00164f98. No assert string names the file, so the name is a
 * placeholder. Written from the game's code. */
#include "global.h"

typedef struct Unk17BC34 {
    /* 0x00 */ char unk_00[0x24];
    /* 0x24 */ u32 flags;
} Unk17BC34;

typedef struct Unk6B0998 {
    /* 0x0 */ char unk_0[0x8];
    /* 0x8 */ s32 fillValue;
} Unk6B0998;

extern "C" {
extern Unk6B0998 D_006B0998;

void FUN_0017bc34(Unk17BC34* self, void* block, u32 size) {
    if (self->flags & 2) {
        memset(block, D_006B0998.fillValue, size);
    }
}
}
