/* armcc 5.04 b82 matched TU. */
/* FUN_0048c868 (0x48C868): whether the byte at +0x14 is nonzero. Written from the game's code. */
#include "global.h"

typedef struct Unk48C868 {
    /* 0x00 */ char unk_00[0x14];
    /* 0x14 */ u8 unk_14;
} Unk48C868;

extern "C" {

bool FUN_0048c868(Unk48C868* self) {
    return self->unk_14 != 0;
}
}
