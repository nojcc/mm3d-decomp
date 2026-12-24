/* armcc 5.04 b82 matched TU. */
/* FUN_0019989c (0x19989C): copies up to the capacity from the object at +0x90. Written from the game's code. */
#include "global.h"

typedef struct Unk19989CB {
    /* 0x00 */ char unk_00[0xC];
    /* 0x0C */ s32 count;
} Unk19989CB;

typedef struct Unk19989CA {
    /* 0x00 */ Unk19989CB* unk_00;
} Unk19989CA;

typedef struct Unk19989C {
    /* 0x00 */ char unk_00[0x90];
    /* 0x90 */ Unk19989CA* unk_90;
} Unk19989C;

extern "C" {

void FUN_0019989c(Unk19989C* self, s32 size, void* src) {
    s32 count = self->unk_90->unk_00->count;

    if (count == 0) {
        count = 4;
    }
    if (size <= count * 12) {
        memcpy((void*)FUN_001807d8(self->unk_90), src, size);
    }
}
}
