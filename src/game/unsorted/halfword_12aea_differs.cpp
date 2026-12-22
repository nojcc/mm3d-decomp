/* armcc 5.04 b82 matched TU. */
/* FUN_0060a518 (0x60A518): whether the halfword at +0x12AEA is set (not -1) and differs from its second argument.
 * Written from the game's code. */
#include "global.h"

typedef struct Unk60A518 {
    /* 0x0 */ char unk_0[0x12AEA];
    /* 0x12AEA */ s16 unk_12AEA;
} Unk60A518;

extern "C" {

bool FUN_0060a518(Unk60A518* self, s16 id) {
    if (self->unk_12AEA == -1 || self->unk_12AEA == id) {
        return false;
    }
    return true;
}
}
