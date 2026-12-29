/* armcc 5.04 b82 matched TU. */
/* FUN_00180404 (0x180404): returns 0 when the byte at +0x98 is 0, and otherwise what FUN_00146004 returns for
 * +0x114. FUN_001c677c (0x1C677C): returns 0 when the byte at +0x98 is 0, and otherwise what FUN_001cdc6c returns
 * for +0x114 and its argument. Written from the game's code. */
#include "global.h"
#include "sound/player.h"
#include "unk_146004.h"

extern "C" {

s32 FUN_00180404(Unk17C7AC* self) {
    if (self->unk_98 == 0) {
        return 0;
    }
    return FUN_00146004(&self->unk_0114);
}

s32 FUN_001c677c(Unk17C7AC* self, Unk1CDC6C* out) {
    if (self->unk_98 == 0) {
        return 0;
    }
    return FUN_001cdc6c(&self->unk_0114, out);
}
}
