/* armcc 5.04 b82 matched TU. */
/* FUN_00199244 (0x199244): stores the first word of FUN_001bd4cc's entry for its second argument, from the block at
 * +0x3C, through its third, and returns 1; or returns 0. Written from the game's code. */
#include "sdk/sound_archive.h"

extern "C" {

s32 FUN_00199244(Unk1BD798* self, u32 id, u32* out) {
    u32* entry = (u32*)FUN_001bd4cc(self->info, id);

    if (entry == NULL) {
        return 0;
    }
    *out = *entry;
    return 1;
}
}
