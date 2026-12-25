/* armcc 5.04 b82 matched TU. */
/* FUN_001b4170 (0x1B4170): passes two values to FUN_0017d170 for each player from the range's high four bits to its low
 * four. Written from the game's code. */
#include "global.h"
#include "unk_7cdb30.h"
#include "unk_weak_ref.h"

static inline void Tell(UnkWeakRef* r, s32 a, s32 b) {
    if (r->obj != NULL) {
        FUN_0017d170(r->obj, a, b);
    }
}

void Unk7CDB30::FUN_001b4170(u8 range, s32 a, s32 b) {
    if (unk_40 == 0 && unk_49 == 0) {
        return;
    }
    s32 first = range >> 4;
    s32 last = range & 0xF;

    if (first == 0) {
        first = last;
    }
    for (s32 i = first; i <= last; i++) {
        UnkWeakRef ref((void**)&unk_00[i]);

        Tell(&ref, a, b);
    }
}
