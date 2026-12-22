/* armcc 5.04 b82 matched TU. */
/* FUN_0060a538 (0x60A538): returns the halfword at +0x12AEA of its argument. Written from the game's code. */
#include "global.h"

typedef struct Unk60A538 {
    /* 0x00000 */ char unk_00000[0x12AEA];
    /* 0x12AEA */ s16 unk_12AEA;
} Unk60A538;

extern "C" {

s16 FUN_0060a538(Unk60A538* self) {
    return self->unk_12AEA;
}
}
