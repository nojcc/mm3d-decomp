/* armcc 5.04 b82 matched TU. */
/* FUN_0060bbc4 (0x60BBC4): gives the halfword FUN_0060d2ec returns for an index, or -1 while the byte at +0x98 is
 * 0. Written from the game's code. */
#include "global.h"
#include "unk_weak_ref.h"

extern "C" {

s32 FUN_0060bbc4(Unk19416C* self, s32 arg1, s16* out) {
    s32 value;

    if (self->unk_98 != 0) {
        value = FUN_0060d2ec(&self->unk_124, arg1);
    } else {
        value = -1;
    }
    *out = value;
    return true;
}
}
