/* armcc 5.04 b82 matched TU. */
/* FUN_0014169c (0x14169C): changes what it holds at +0xA8, which counts its holders at +0x4F5. Written from the
 * game's code. */
#include "global.h"

struct Unk14169CRef {
    /* 0x000 */ char unk_000[0x4F5];
    /* 0x4F5 */ u8 unk_4F5; // how many hold it
};

struct Unk14169C {
    /* 0x00 */ char unk_00[0xA8];
    /* 0xA8 */ Unk14169CRef* unk_A8;
};

extern "C" {

void FUN_0014169c(Unk14169C* self, Unk14169CRef* ref) {
    if (self->unk_A8 != NULL) {
        self->unk_A8->unk_4F5--;
    }
    self->unk_A8 = ref;
    if (ref != NULL) {
        ref->unk_4F5++;
    }
}
}
