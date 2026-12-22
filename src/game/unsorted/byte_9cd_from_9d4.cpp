/* armcc 5.04 b82 matched TU. */
/* FUN_0040d338 (0x40D338): copies the byte at +1 of the object at +0x9D4 to +0x9CD, and returns 0. Written from the
 * game's code. */
#include "global.h"

typedef struct Unk40D338Sub {
    /* 0x0 */ char unk_0[0x1];
    /* 0x1 */ u8 unk_1;
} Unk40D338Sub;

typedef struct Unk40D338 {
    /* 0x000 */ char unk_000[0x9CD];
    /* 0x9CD */ u8 unk_9CD;
    /* 0x9CE */ char unk_9CE[0x6];
    /* 0x9D4 */ Unk40D338Sub* unk_9D4;
} Unk40D338;

extern "C" {

s32 FUN_0040d338(Unk40D338* self) {
    self->unk_9CD = self->unk_9D4->unk_1;
    return false;
}
}
