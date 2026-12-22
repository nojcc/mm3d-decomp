/* armcc 5.04 b82 matched TU. */
/* FUN_001380b4 (0x1380B4): clears the halfword at the start of the member at +0x86AC. Written from the game's code. */
#include "global.h"

typedef struct Unk1380B4Sub {
    /* 0x0 */ s16 unk_0;
} Unk1380B4Sub;

typedef struct Unk1380B4 {
    /* 0x0000 */ char unk_0000[0x86AC];
    /* 0x86AC */ Unk1380B4Sub unk_86AC;
} Unk1380B4;

extern "C" {

void FUN_001380b4(Unk1380B4* self) {
    Unk1380B4Sub* sub = &self->unk_86AC;

    sub->unk_0 = 0;
}
}
