/* armcc 5.04 b82 matched TU. */
/* FUN_005c5f48 (0x5C5F48): sets the float at +4 and the four words after it. Written from the game's code. */
#include "global.h"

typedef struct Unk5C5F48 {
    /* 0x00 */ void* vtable;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ void* unk_08;
    /* 0x0C */ void* unk_0C;
    /* 0x10 */ void* unk_10;
    /* 0x14 */ void* unk_14;
} Unk5C5F48;

extern "C" {

void FUN_005c5f48(Unk5C5F48* self, f32 value, void* a, void* b, void* c, void* d) {
    self->unk_04 = value;
    self->unk_08 = d;
    self->unk_0C = c;
    self->unk_10 = a;
    self->unk_14 = b;
}
}
