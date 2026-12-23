/* armcc 5.04 b82 matched TU. */
/* FUN_005f8024 (0x5F8024): sets a value on each of its fourteen parts but one of the two that take turns, and on its
 * last. Written from the game's code. */
#include "global.h"

struct Unk5F8024Part {
    char unk_000[0x184];
    s32 unk_184;
};
struct Unk5F8024 {
    char unk_000[0x170];
    Unk5F8024Part* parts[14];
    Unk5F8024Part* unk_1A8;
};

extern "C" {

void FUN_005f8024(Unk5F8024* self, s32 value, s32 arg2) {
    s32 i;

    for (i = 0; i < 14; i++) {
        if (i == 6 && arg2 != 0) {
            continue;
        }
        if (i == 7 && arg2 == 0) {
            continue;
        }
        self->parts[i]->unk_184 = value;
    }
    self->unk_1A8->unk_184 = value;
}
}
