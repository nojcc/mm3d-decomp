/* armcc 5.04 b82 matched TU. */
/* FUN_00198690 (0x198690): sets the two halfwords and the float between them. Written from the game's code. */
#include "global.h"

typedef struct Unk198690 {
    /* 0x0 */ u16 unk_0;
    /* 0x2 */ u16 unk_2;
    /* 0x4 */ f32 unk_4;
} Unk198690;

extern "C" {

void FUN_00198690(Unk198690* self, u16 a, u16 b, f32 value) {
    self->unk_0 = a;
    self->unk_4 = value;
    self->unk_2 = b;
}
}
