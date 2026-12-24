/* armcc 5.04 b82 matched TU. */
/* FUN_0017aeac (0x17AEAC): when FUN_001c12b0 allows it, stores a value at +2 and passes it to FUN_0017b07c with
 * D_007C1754. Written from the game's code. */
#include "global.h"
#include "unk_voices.h"

struct Unk17AEAC {
    void Set(s32 value) {
        if (FUN_001c12b0()) {
            unk_2 = value;
            FUN_0017b07c(&D_007C1754, value);
        }
    }

    /* 0x0 */ char unk_0[0x2];
    /* 0x2 */ u8 unk_2;
};

extern "C" {

void FUN_0017aeac(Unk17AEAC* self, s32 value) {
    self->Set(value);
}
}
