/* armcc 5.04 b82 matched TU. */
/* FUN_005f4b30 (0x5F4B30): stores its argument at +0x184 of each of the three objects at +0x194. Written from the
 * game's code. */
#include "global.h"

typedef struct Unk5F4B30Sub {
    /* 0x000 */ char unk_000[0x184];
    /* 0x184 */ u32 unk_184;
} Unk5F4B30Sub;

typedef struct Unk5F4B30 {
    /* 0x000 */ char unk_000[0x194];
    /* 0x194 */ Unk5F4B30Sub* unk_194[3];
} Unk5F4B30;

extern "C" {

void FUN_005f4b30(Unk5F4B30* self, u32 value) {
    self->unk_194[0]->unk_184 = value;
    self->unk_194[1]->unk_184 = value;
    self->unk_194[2]->unk_184 = value;
}
}
