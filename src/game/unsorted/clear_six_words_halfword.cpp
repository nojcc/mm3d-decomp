/* armcc 5.04 b82 matched TU. */
/* FUN_00168284 (0x168284): clears six words and the halfword at +0x18, and returns the object. Written from the game's
 * code. */
#include "global.h"

typedef struct Unk168284 {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ u32 unk_08;
    /* 0x0C */ u32 unk_0C;
    /* 0x10 */ u32 unk_10;
    /* 0x14 */ u32 unk_14;
    /* 0x18 */ u16 unk_18;
} Unk168284;

extern "C" {

void* FUN_00168284(Unk168284* self) {
    self->unk_00 = 0;
    self->unk_04 = 0;
    self->unk_08 = 0;
    self->unk_0C = 0;
    self->unk_10 = 0;
    self->unk_14 = 0;
    self->unk_18 = 0;
    return self;
}
}
