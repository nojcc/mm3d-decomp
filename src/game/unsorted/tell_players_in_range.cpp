/* armcc 5.04 b82 matched TU. */
/* FUN_001b4170 (0x1B4170): passes two values to FUN_0017d170 for each player from the range's high four bits to its low
 * four. FUN_00112d54 (0x112D54): tells player 14 when unk_40 or unk_49 is set, with a 1 when FUN_0011e5a0 says so and a
 * 0 otherwise while unk_49 is clear, and fades all 16 sound handles to unk_44. Written from the game's code. */
#include "global.h"
#include "unk_7cdb30.h"
#include "unk_weak_ref.h"

static inline void Tell(UnkWeakRef* r, s32 a, s32 b) {
    if (r->obj != NULL) {
        FUN_0017d170(r->obj, a, b);
    }
}

inline void Unk7CDB30::TellPlayer(s32 i, s32 a, s32 b) {
    UnkWeakRef ref((void**)&unk_00[i]);

    Tell(&ref, a, b);
}

void Unk7CDB30::FUN_00112d54(PlayState* play) {
    s32 i;

    if (unk_40 || unk_49) {
        if (FUN_0011e5a0(play)) {
            TellPlayer(14, 1, 1);
        } else if (!unk_49) {
            TellPlayer(14, 1, 0);
        }
        for (i = 0; i < 16; i++) {
            unk_00[i].Fade(unk_44, 0);
        }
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
