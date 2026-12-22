/* armcc 5.04 b82 matched TU. */
/* FUN_00199244 (0x199244): stores the first word of FUN_001bd4cc's entry for its second argument, from the block at
 * +0x3C, through its third, and returns 1; or returns 0. Written from the game's code. */
#include "global.h"

typedef struct Unk1BD4CC Unk1BD4CC;

typedef struct Unk199244 {
    /* 0x0 */ char unk_0[0x3C];
    /* 0x3C */ Unk1BD4CC* block;
} Unk199244;

extern "C" {

void* FUN_001bd4cc(Unk1BD4CC* self, u32 id); // 0x1BD4CC

s32 FUN_00199244(Unk199244* self, u32 id, u32* out) {
    u32* entry = (u32*)FUN_001bd4cc(self->block, id);

    if (entry == NULL) {
        return 0;
    }
    *out = *entry;
    return 1;
}
}
