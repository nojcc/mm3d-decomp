/* armcc 5.04 b82 matched TU. */
/* FUN_0017be5c (0x17BE5C): ends the clip ranges of the bone's four tracks once. Written from the game's code. */
#include "global.h"

struct Unk17BE5CT {
    char x[16];
};
struct Unk17BE5C {
    u32 a;
    u32 unk_04;
    Unk17BE5CT tracks[4];
    char x[12];
    u8 unk_54, unk_55;
};

extern "C" {

void FUN_0017be5c(Unk17BE5C* self, u32 a) {
    s32 i;

    if (self->unk_54 != 0) {
        return;
    }
    self->unk_04 = a;
    for (i = 0; i < 4; i++) {
        FUN_00194528(&self->tracks[i], i == 0 ? 0x7FFFFFFF : 1);
    }
    self->unk_54 = 1;
    self->unk_55 = 0;
}
}
