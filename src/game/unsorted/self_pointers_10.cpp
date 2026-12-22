/* armcc 5.04 b82 matched TU. */
/* FUN_00110270 (0x110270): points the words at +0x10, +0 and +4 at the object itself. Written from the game's
 * code. */
#include "global.h"

typedef struct Unk110270 {
    /* 0x00 */ struct Unk110270* unk_00;
    /* 0x04 */ struct Unk110270* unk_04;
    /* 0x08 */ char unk_08[0x8];
    /* 0x10 */ struct Unk110270* unk_10;
} Unk110270;

extern "C" {

void FUN_00110270(Unk110270* self) {
    self->unk_10 = self;
    self->unk_00 = self;
    self->unk_04 = self;
}
}
