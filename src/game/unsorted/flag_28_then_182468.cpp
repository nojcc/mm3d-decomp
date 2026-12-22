/* armcc 5.04 b82 matched TU. */
/* FUN_00182454 (0x182454): sets the byte at +0x28 to 1, then calls FUN_00182468 on the member at +0x38 with 0. Written
 * from the game's code. */
#include "global.h"

typedef struct Unk182454 {
    /* 0x00 */ char unk_00[0x28];
    /* 0x28 */ u8 unk_28;
    /* 0x29 */ char unk_29[0xF];
    /* 0x38 */ char unk_38[0x4];
} Unk182454;

extern "C" {

void FUN_00182454(Unk182454* self) {
    self->unk_28 = true;
    FUN_00182468(self->unk_38, 0);
}
}
