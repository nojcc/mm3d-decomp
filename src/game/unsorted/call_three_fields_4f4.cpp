/* armcc 5.04 b82 matched TU. */
/* FUN_005018ac (0x5018AC): calls FUN_005018c8 on the fields at +0x4F4, +0x4FC and +0x504. Written from the game's
 * code. */
#include "global.h"

typedef struct Unk5018AC {
    /* 0x000 */ char unk_000[0x4F4];
    /* 0x4F4 */ char unk_4F4[0x8];
    /* 0x4FC */ char unk_4FC[0x8];
    /* 0x504 */ char unk_504[0x8];
} Unk5018AC;

extern "C" {

void FUN_005018ac(Unk5018AC* self) {
    FUN_005018c8(self->unk_4F4, self->unk_4FC, self->unk_504);
}
}
